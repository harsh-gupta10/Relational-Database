#include "secondary_index.h"

SecondaryIndex::SecondaryIndex(string tableName, string columnName)
{
  this->tableName = tableName;
  this->columnName = columnName;

  // Get the column index from the table
  Table *table = tableCatalogue.getTable(tableName);
  if (table)
  {
    this->columnIndex = table->getColumnIndex(columnName);
  }
  else
  {
    logger.log("SecondaryIndex: Table not found");
    this->columnIndex = -1;
  }

  // Load the index
  readIndex();
}

void SecondaryIndex::readIndex()
{
  // Clear existing entries
  indexEntries.clear();

  // First, determine how many index blocks exist
  int blockNo = 0;
  bool moreBlocks = true;

  while (moreBlocks)
  {
    string indexFileName = "../data/indices/" + tableName + "_" + columnName + "_Indexfile_" + to_string(blockNo);
    ifstream indexFile(indexFileName);

    if (!indexFile)
    {
      if (blockNo == 0)
      {
        logger.log("SecondaryIndex::readIndex: No index files found");
      }
      moreBlocks = false;
      continue;
    }

    // Read number of distinct values in this block
    int distinctCount;
    indexFile >> distinctCount;

    // Read each distinct value and its block pointer list
    for (int i = 0; i < distinctCount; i++)
    {
      IndexEntry entry;
      indexFile >> entry.fieldValue;

      // Read comma-separated list of block pointers
      string blockPointerList;
      indexFile >> blockPointerList;

      // Parse the comma-separated list
      stringstream ss(blockPointerList);
      string blockPointerName;
      vector<string> blockPointers;

      while (getline(ss, blockPointerName, ','))
      {
        blockPointers.push_back(blockPointerName);
      }

      entry.blockPointers = blockPointers;
      entry.blockCount = blockPointers.size();

      // Count total records by examining first block pointer
      entry.recordCount = 0;
      if (!blockPointers.empty())
      {
        string firstBPFile = "../data/indices/" + blockPointers[0];
        ifstream bpFile(firstBPFile);
        if (bpFile)
        {
          int count;
          bpFile >> count;
          entry.recordCount = count;
          bpFile.close();
        }
      }

      indexEntries.push_back(entry);
    }

    indexFile.close();
    blockNo++;
  }

  logger.log("SecondaryIndex::readIndex: Loaded " + to_string(indexEntries.size()) + " index entries from " + to_string(blockNo) + " blocks");

  // Sort indexEntries for binary search
  sort(indexEntries.begin(), indexEntries.end(), [](const IndexEntry &a, const IndexEntry &b)
       { return a.fieldValue < b.fieldValue; });
}

int SecondaryIndex::binarySearch(int fieldValue)
{
  int left = 0;
  int right = indexEntries.size() - 1;

  while (left <= right)
  {
    int mid = left + (right - left) / 2;

    if (indexEntries[mid].fieldValue == fieldValue)
      return mid;

    if (indexEntries[mid].fieldValue < fieldValue)
      left = mid + 1;
    else
      right = mid - 1;
  }

  return -1; // Not found
}

vector<pair<int, int>> SecondaryIndex::search(int value)
{
  logger.log("SecondaryIndex::search for value " + to_string(value));

  vector<pair<int, int>> results;

  // Ensure index is loaded
  if (indexEntries.empty())
  {
    readIndex();
  }

  // Find the index entry
  int entryIndex = binarySearch(value);
  if (entryIndex == -1)
  {
    logger.log("SecondaryIndex::search: Value " + to_string(value) + " not found in index");
    return results; // Not found
  }

  // Get list of block pointers for this value
  vector<string> blockPointers = indexEntries[entryIndex].blockPointers;

  // Read all block pointers for this value
  for (const string &bpName : blockPointers)
  {
    string bpFileName = "../data/indices/" + bpName;
    ifstream bpFile(bpFileName);

    if (!bpFile)
    {
      logger.log("SecondaryIndex::search: Failed to open block pointer file " + bpFileName);
      continue;
    }

    // Read number of records in this block
    int numRecords;
    bpFile >> numRecords;

    // Read all record pointers
    for (int i = 0; i < numRecords; i++)
    {
      int pageNo, recordNo;
      bpFile >> pageNo >> recordNo;
      results.push_back({pageNo, recordNo});
    }

    bpFile.close();
  }

  logger.log("SecondaryIndex::search: Found " + to_string(results.size()) + " records for value " + to_string(value));
  return results;
}

vector<pair<int, int>> SecondaryIndex::rangeSearch(int lowerBound, int upperBound)
{
  logger.log("SecondaryIndex::rangeSearch from " + to_string(lowerBound) + " to " + to_string(upperBound));

  vector<pair<int, int>> results;
  set<pair<int, int>> uniqueResults; // To eliminate duplicates

  // Ensure index is loaded
  if (indexEntries.empty())
  {
    readIndex();
  }

  // Iterate through index entries within the range
  for (const auto &entry : indexEntries)
  {
    if (entry.fieldValue >= lowerBound && entry.fieldValue <= upperBound)
    {
      // Get records for this value
      vector<pair<int, int>> valueResults = search(entry.fieldValue);

      // Add to unique results set
      for (const auto &result : valueResults)
      {
        uniqueResults.insert(result);
      }
    }
  }

  // Convert set back to vector
  results.insert(results.end(), uniqueResults.begin(), uniqueResults.end());

  logger.log("SecondaryIndex::rangeSearch: Found " + to_string(results.size()) + " total records in range");
  return results;
}

string SecondaryIndex::getTableName() const
{
  return tableName;
}

string SecondaryIndex::getColumnName() const
{
  return columnName;
}

bool SecondaryIndex::createIndex()
{
  logger.log("SecondaryIndex::createIndex");

  if (columnIndex == -1)
  {
    logger.log("SecondaryIndex::createIndex: Invalid column index");
    return false;
  }

  Table *table = tableCatalogue.getTable(tableName);
  if (!table)
  {
    logger.log("SecondaryIndex::createIndex: Table not found");
    return false;
  }

  // Create index directory if it doesn't exist
  string indexDir = "../data/indices/";
  if (!filesystem::exists(indexDir))
  {
    filesystem::create_directories(indexDir);
  }

  // First pass: collect unique values in batches to manage memory constraints
  int totalBlocks = table->blockCount;
  map<int, vector<pair<int, int>>> valueToRecords; // Maps field values to (pageNo, recordNo) pairs

  // Process the entire table
  for (int blockIndex = 0; blockIndex < totalBlocks; blockIndex++)
  {
    // Get the page
    Page page = bufferManager.getPage(tableName, blockIndex);
    int rowsInBlock = table->rowsPerBlockCount[blockIndex];

    // Process each row in the page
    for (int rowIndex = 0; rowIndex < rowsInBlock; rowIndex++)
    {
      // Get the value from the indexed column
      int fieldValue = page.getRow(rowIndex)[columnIndex];

      // Add record pointer to the map
      valueToRecords[fieldValue].push_back({blockIndex, rowIndex});
    }
  }

  logger.log("SecondaryIndex::createIndex: Found " + to_string(valueToRecords.size()) + " unique values");

  // Constants for file sizes
  const int MAX_DISTINCT_VALUES_PER_INDEX_BLOCK = 100; // Max distinct values per index file
  const int MAX_RECORDS_PER_BP_BLOCK = 1000;           // Max record pointers per block pointer file

  // Second pass: Create block pointer files and index files
  int indexBlockCount = 0;
  int distinctValuesInCurrentBlock = 0;

  // Open first index file
  string currentIndexFileName = indexDir + tableName + "_" + columnName + "_Indexfile_" + to_string(indexBlockCount);
  ofstream currentIndexFile(currentIndexFileName);

  if (!currentIndexFile)
  {
    logger.log("SecondaryIndex::createIndex: Failed to create index file " + currentIndexFileName);
    return false;
  }

  // Reserve space for count at the beginning
  currentIndexFile << "          " << endl; // Placeholder for distinct count

  // Process each unique value
  for (const auto &[value, records] : valueToRecords)
  {
    // Check if we need a new index block
    if (distinctValuesInCurrentBlock >= MAX_DISTINCT_VALUES_PER_INDEX_BLOCK)
    {
      // Update distinct count at the beginning
      long pos = currentIndexFile.tellp();
      currentIndexFile.seekp(0);
      currentIndexFile << distinctValuesInCurrentBlock;
      currentIndexFile.seekp(pos);

      // Close current index file and open a new one
      currentIndexFile.close();
      indexBlockCount++;
      distinctValuesInCurrentBlock = 0;

      currentIndexFileName = indexDir + tableName + "_" + columnName + "_Indexfile_" + to_string(indexBlockCount);
      currentIndexFile.open(currentIndexFileName);

      if (!currentIndexFile)
      {
        logger.log("SecondaryIndex::createIndex: Failed to create index file " + currentIndexFileName);
        return false;
      }

      // Reserve space for count
      currentIndexFile << "          " << endl;
    }

    // Create block pointer files for this value
    vector<string> bpNames;
    int bpBlockCount = 0;
    int recordsProcessed = 0;

    while (recordsProcessed < records.size())
    {
      // Create block pointer file name
      string bpFileName = "BP_" + tableName + "_" + columnName + "_" + to_string(value) + "_" + to_string(bpBlockCount);
      string bpFilePath = indexDir + bpFileName;
      ofstream bpFile(bpFilePath);

      if (!bpFile)
      {
        logger.log("SecondaryIndex::createIndex: Failed to create block pointer file " + bpFilePath);
        continue;
      }

      // Calculate how many records to write in this BP file
      int recordsToWrite = min(MAX_RECORDS_PER_BP_BLOCK, (int)records.size() - recordsProcessed);

      // Write record count
      bpFile << recordsToWrite << endl;

      // Write record pointers
      for (int i = 0; i < recordsToWrite; i++)
      {
        bpFile << records[recordsProcessed + i].first << " " << records[recordsProcessed + i].second << endl;
      }

      bpFile.close();
      bpNames.push_back(bpFileName);
      bpBlockCount++;
      recordsProcessed += recordsToWrite;
    }

    // Write to index file: value and comma-separated list of BP files
    currentIndexFile << value << " ";

    // Create comma-separated list of BP files
    string bpList = "";
    for (size_t i = 0; i < bpNames.size(); i++)
    {
      bpList += bpNames[i];
      if (i < bpNames.size() - 1)
      {
        bpList += ",";
      }
    }

    currentIndexFile << bpList << endl;
    distinctValuesInCurrentBlock++;
  }

  // Update count in the last index file
  long pos = currentIndexFile.tellp();
  currentIndexFile.seekp(0);
  currentIndexFile << distinctValuesInCurrentBlock;
  currentIndexFile.seekp(pos);
  currentIndexFile.close();

  // Update in-memory index
  readIndex();

  logger.log("SecondaryIndex::createIndex: Index created successfully with " +
             to_string(indexBlockCount + 1) + " index blocks");
  return true;
}

bool SecondaryIndex::updateIndex(int newValue)
{
  logger.log("SecondaryIndex::updateIndex for value " + to_string(newValue));

  if (columnIndex == -1)
  {
    logger.log("SecondaryIndex::updateIndex: Invalid column index");
    return false;
  }

  // Ensure index is loaded
  if (indexEntries.empty())
  {
    readIndex();
  }

  // Check if the value already exists in the index
  int entryIndex = binarySearch(newValue);
  if (entryIndex != -1)
  {
    logger.log("SecondaryIndex::updateIndex: Value " + to_string(newValue) + " already exists in index");    
    return true; // Value already indexed
  }

  // Add the new value to the index
  IndexEntry newEntry;
  newEntry.fieldValue = newValue;
  newEntry.blockCount = 0;
  newEntry.recordCount = 0;

  // Create a new block pointer file for the new value
  string bpFileName = "BP_" + tableName + "_" + columnName + "_" + to_string(newValue) + "_0";
  string bpFilePath = "../data/indices/" + bpFileName;
  ofstream bpFile(bpFilePath);

  if (!bpFile)
  {
    logger.log("SecondaryIndex::updateIndex: Failed to create block pointer file " + bpFilePath);
    return false;
  }

  // Write an empty block pointer file
  bpFile << 0 << endl; // No records initially
  bpFile.close();

  // Update the new entry
  newEntry.blockPointers.push_back(bpFileName);
  newEntry.blockCount = 1;

  // Add the new entry to the in-memory index
  indexEntries.push_back(newEntry);

  // Sort the index entries to maintain order
  sort(indexEntries.begin(), indexEntries.end(), [](const IndexEntry &a, const IndexEntry &b)
       { return a.fieldValue < b.fieldValue; });

  // Write the updated index back to disk
  createIndex();

  logger.log("SecondaryIndex::updateIndex: Value " + to_string(newValue) + " added to index");
  return true;
}
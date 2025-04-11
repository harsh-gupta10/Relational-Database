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

  // // Load the index
  readIndex();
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

  // First pass: collect unique values and their record pointers from the table
  map<int, vector<pair<int, int>>> valueToRecordPointers;

  Cursor cursor(tableName, 0);
  vector<int> row = cursor.getNext();

  while (!row.empty())
  {
    // Get the value from the indexed column
    int fieldValue = row[columnIndex];
    int currentBlockIndex = cursor.pageIndex;
    int currentRowIndex = cursor.pagePointer - 1; // -1 because pagePointer was incremented in getNext()

    // Add to our mapping
    valueToRecordPointers[fieldValue].push_back({currentBlockIndex, currentRowIndex});

    row = cursor.getNext();
  }

  // Create the top-level index file
  string indexFileName = indexDir + tableName + "_" + columnName + "_index";
  ofstream indexFile(indexFileName);

  if (!indexFile)
  {
    logger.log("SecondaryIndex::createIndex: Failed to create index file");
    return false;
  }

  // Write index metadata
  indexFile << tableName << endl;
  indexFile << columnName << endl;
  indexFile << columnIndex << endl;
  indexFile << valueToRecordPointers.size() << endl;

  // Create record pointer files for each unique value and add entries to top-level index
  for (const auto &[value, recordPointers] : valueToRecordPointers)
  {
    // Create the record pointer file name
    string pointerFileName = indexDir + tableName + "_" + columnName + "_" + to_string(value);

    // Write the pointer file with all record locations for this value
    ofstream pointerFile(pointerFileName);

    if (!pointerFile)
    {
      logger.log("SecondaryIndex::createIndex: Failed to create pointer file for value " + to_string(value));
      continue;
    }

    // Write metadata for pointer file
    pointerFile << recordPointers.size() << endl;

    // Write all record pointers
    for (const auto &[blockIndex, rowIndex] : recordPointers)
    {
      pointerFile << blockIndex << " " << rowIndex << endl;
    }

    pointerFile.close();

    // Add entry to the top-level index
    indexFile << value << endl;

    // Store in memory for future lookups
    IndexEntry entry;
    entry.fieldValue = value;
    indexEntries.push_back(entry);
  }

  indexFile.close();

  logger.log("SecondaryIndex::createIndex: Index created successfully");
  return true;
}

void SecondaryIndex::readIndex()
{
  logger.log("SecondaryIndex::readIndex");

  // Clear existing data
  indexEntries.clear();

  // Open index file
  string indexFileName = "../data/indices/" + tableName + "_" + columnName + "_index";
  ifstream indexFile(indexFileName);

  if (!indexFile)
  {
    logger.log("SecondaryIndex::readIndex: Failed to open index file");
    return;
  }

  // Read metadata
  string tableNameFromFile, columnNameFromFile;
  int columnIndexFromFile, numEntries;

  indexFile >> tableNameFromFile;
  indexFile >> columnNameFromFile;
  indexFile >> columnIndexFromFile;
  indexFile >> numEntries;

  // Verify metadata
  if (tableNameFromFile != tableName || columnNameFromFile != columnName)
  {
    logger.log("SecondaryIndex::readIndex: Metadata mismatch");
    return;
  }

  this->columnIndex = columnIndexFromFile;

  // Read index entries (unique field values)
  for (int i = 0; i < numEntries; i++)
  {
    int value;
    indexFile >> value;

    IndexEntry entry;
    entry.fieldValue = value;
    indexEntries.push_back(entry);
  }

  indexFile.close();
}

vector<pair<int, int>> SecondaryIndex::search(int value)
{
  logger.log("SecondaryIndex::search");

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
    return results; // Not found
  }

  // Open the record pointer file for this value
  string pointerFileName = "../data/indices/" + tableName + "_" + columnName + "_" + to_string(value);
  ifstream pointerFile(pointerFileName);

  if (!pointerFile)
  {
    logger.log("SecondaryIndex::search: Failed to open pointer file for value " + to_string(value));
    return results;
  }

  // Read number of records
  int numRecords;
  pointerFile >> numRecords;

  // Read all record pointers
  for (int i = 0; i < numRecords; i++)
  {
    int blockIndex, rowIndex;
    pointerFile >> blockIndex >> rowIndex;
    results.push_back({blockIndex, rowIndex});
  }

  pointerFile.close();
  return results;
}

vector<pair<int, int>> SecondaryIndex::rangeSearch(int lowerBound, int upperBound)
{
  logger.log("SecondaryIndex::rangeSearch");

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
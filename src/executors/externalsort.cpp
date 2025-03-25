#include "externalsort.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>

ExternalSort::ExternalSort(Table *table,
                           const vector<string> &sortColumns,
                           const vector<bool> &sortDirections)
    : table(table), sortColumns(sortColumns), sortDirections(sortDirections) {}

string ExternalSort::generateTempFileName(int runNumber)
{
  // Generate a unique temporary filename
  auto now = std::chrono::system_clock::now();
  auto now_c = std::chrono::system_clock::to_time_t(now);
  std::stringstream ss;
  ss << "../data/temp/" << table->tableName
     << "_run_" << runNumber
     << "_" << std::put_time(std::localtime(&now_c), "%Y%m%d%H%M%S")
     << ".tmp";
  return ss.str();
}

bool ExternalSort::compareRows(const vector<int> &a, const vector<int> &b)
{
  for (size_t i = 0; i < sortColumns.size(); ++i)
  {
    int colIndex = table->getColumnIndex(sortColumns[i]);
    if (a[colIndex] != b[colIndex])
    {
      return sortDirections[i] ? a[colIndex] < b[colIndex] : a[colIndex] > b[colIndex];
    }
  }
  return false;
}

void ExternalSort::sortRun(vector<vector<int>> &run)
{
  // Sort the run using the custom comparator
  std::sort(run.begin(), run.end(),
            [this](const vector<int> &a, const vector<int> &b)
            {
              return this->compareRows(a, b);
            });
}

vector<vector<int>> ExternalSort::readBlockFromFile(ifstream &file)
{
  vector<vector<int>> block;
  vector<int> row(table->columnCount, 0);

  // Read block of rows
  for (int i = 0; i < table->maxRowsPerBlock && !file.eof(); ++i)
  {
    bool validRow = true;
    for (int j = 0; j < table->columnCount; ++j)
    {
      if (!(file >> row[j]))
      {
        validRow = false;
        break;
      }
    }
    if (validRow)
    {
      block.push_back(row);
    }
  }

  return block;
}

void ExternalSort::writeBlockToFile(ofstream &file, const vector<vector<int>> &block)
{
  for (const auto &row : block)
  {
    for (size_t j = 0; j < row.size(); ++j)
    {
      file << row[j];
      if (j < row.size() - 1)
        file << " ";
    }
    file << "\n";
  }
}

void ExternalSort::performExternalSort()
{
  logger.log("ExternalSort::performExternalSort");

  // Vector to store temporary run files
  vector<string> runFiles;

  // Cursor to read original table
  Cursor cursor = table->getCursor();

  // Sorting Phase: Create sorted runs
  int runNumber = 0;
  vector<vector<int>> currentRun;

  // Read and process rows
  vector<int> row;
  while (!(row = cursor.getNext()).empty())
  {
    currentRun.push_back(row);

    // If run is full, sort and write to temporary file
    if (currentRun.size() >= table->maxRowsPerBlock * EXTERNAL_SORT_BUFFER_BLOCKS)
    {
      // Sort the run
      sortRun(currentRun);

      // Write to temporary file
      string tempFileName = generateTempFileName(runNumber++);
      ofstream tempFile(tempFileName);

      for (const auto &sortedRow : currentRun)
      {
        for (size_t j = 0; j < sortedRow.size(); ++j)
        {
          tempFile << sortedRow[j];
          if (j < sortedRow.size() - 1)
            tempFile << " ";
        }
        tempFile << "\n";
      }
      tempFile.close();

      // Store the temporary file name
      runFiles.push_back(tempFileName);

      // Reset current run
      currentRun.clear();
    }
  }

  // Handle last run if not empty
  if (!currentRun.empty())
  {
    // Sort the last run
    sortRun(currentRun);

    // Write to temporary file
    string tempFileName = generateTempFileName(runNumber++);
    ofstream tempFile(tempFileName);

    for (const auto &sortedRow : currentRun)
    {
      for (size_t j = 0; j < sortedRow.size(); ++j)
      {
        tempFile << sortedRow[j];
        if (j < sortedRow.size() - 1)
          tempFile << " ";
      }
      tempFile << "\n";
    }
    tempFile.close();

    // Store the temporary file name
    runFiles.push_back(tempFileName);
  }

  // Merging Phase
  while (runFiles.size() > 1)
  {
    vector<string> newRunFiles;

    // Merge runs in groups
    for (size_t i = 0; i < runFiles.size();)
    {
      // Determine how many runs to merge in this pass
      size_t runsToMerge = std::min(
          static_cast<size_t>(EXTERNAL_SORT_BUFFER_BLOCKS - 1),
          runFiles.size() - i);

      // Open input files
      vector<ifstream> inputFiles;
      for (size_t j = 0; j < runsToMerge; ++j)
      {
        inputFiles.emplace_back(runFiles[i + j]);
      }

      // Create output file for merged run
      string mergedRunFile = generateTempFileName(runNumber++);
      ofstream mergedFile(mergedRunFile);

      // Custom comparator for priority queue
      auto comp = [this](const pair<vector<int>, size_t> &a,
                         const pair<vector<int>, size_t> &b)
      {
        return !this->compareRows(a.first, b.first);
      };

      // Explicitly specify the priority queue type
      priority_queue<
          pair<vector<int>, size_t>,
          vector<pair<vector<int>, size_t>>,
          decltype(comp)>
          pq(comp);

      // Read first block from each file
      vector<vector<vector<int>>> currentBlocks(runsToMerge);
      for (size_t j = 0; j < runsToMerge; ++j)
      {
        currentBlocks[j] = readBlockFromFile(inputFiles[j]);
        if (!currentBlocks[j].empty())
        {
          pq.push(make_pair(currentBlocks[j][0], j));
        }
      }

      // Merge process
      vector<vector<int>> outputBlock;
      while (!pq.empty())
      {
        auto topPair = pq.top();
        pq.pop();

        auto row = topPair.first;
        auto fileIndex = topPair.second;

        // Write row to output
        outputBlock.push_back(row);

        // If output block is full, write to file
        if (outputBlock.size() >= table->maxRowsPerBlock)
        {
          writeBlockToFile(mergedFile, outputBlock);
          outputBlock.clear();
        }

        // Remove this row from its block
        currentBlocks[fileIndex].erase(currentBlocks[fileIndex].begin());

        // If block is empty, read next block
        if (currentBlocks[fileIndex].empty())
        {
          currentBlocks[fileIndex] = readBlockFromFile(inputFiles[fileIndex]);
        }

        // If new block is not empty, add to priority queue
        if (!currentBlocks[fileIndex].empty())
        {
          pq.push(make_pair(currentBlocks[fileIndex][0], fileIndex));
        }
      }

      // Write any remaining rows
      if (!outputBlock.empty())
      {
        writeBlockToFile(mergedFile, outputBlock);
      }

      mergedFile.close();
      newRunFiles.push_back(mergedRunFile);

      // Close input files
      for (auto &file : inputFiles)
      {
        file.close();
      }

      // Move to next group of runs
      i += runsToMerge;
    }

    // Replace old runs with new merged runs
    runFiles = newRunFiles;
  }

  // Final step: Replace original table with sorted table
  if (!runFiles.empty())
  {
    // Read final sorted file and update table
    ifstream finalSortedFile(runFiles[0]);

    // Reset table blocks and statistics
    table->blockCount = 0;
    table->rowsPerBlockCount.clear();
    table->distinctValuesInColumns.assign(table->columnCount, unordered_set<int>());
    table->distinctValuesPerColumnCount.assign(table->columnCount, 0);
    table->rowCount = 0;

    // Prepare to write sorted rows back to pages
    vector<int> pageRow(table->columnCount, 0);
    vector<vector<int>> rowsInPage(table->maxRowsPerBlock, pageRow);
    int pageCounter = 0;

    // Read and write sorted rows
    vector<int> row(table->columnCount);
    while (finalSortedFile >> row[0])
    {
      for (int i = 1; i < table->columnCount; ++i)
      {
        finalSortedFile >> row[i];
      }

      // Copy row to page
      for (int columnCounter = 0; columnCounter < table->columnCount; columnCounter++)
      {
        rowsInPage[pageCounter][columnCounter] = row[columnCounter];
      }

      pageCounter++;
      table->updateStatistics(row);

      // When page is full, write page and reset
      if (pageCounter == table->maxRowsPerBlock)
      {
        bufferManager.writePage(table->tableName, table->blockCount, rowsInPage, pageCounter);
        table->blockCount++;
        table->rowsPerBlockCount.emplace_back(pageCounter);
        pageCounter = 0;
      }
    }

    // Write any remaining rows in the last page
    if (pageCounter > 0)
    {
      rowsInPage.resize(pageCounter);
      bufferManager.writePage(table->tableName, table->blockCount, rowsInPage, pageCounter);
      table->blockCount++;
      table->rowsPerBlockCount.emplace_back(pageCounter);
    }

    // Clean up temporary files
    cleanupTempFiles(runFiles);
  }

  // Optional: Print the sorted table to confirm
  table->print();
}

void ExternalSort::cleanupTempFiles(const vector<string> &tempFiles)
{
  for (const auto &file : tempFiles)
  {
    remove(file.c_str());
  }
}
#ifndef SECONDARY_INDEX_H
#define SECONDARY_INDEX_H

#include "global.h"

/**
 * @brief Structure to represent an index entry with field value and block pointer
 */
struct IndexEntry
{
  int fieldValue;   // Key value
  int blockPointer; // Pointer to block containing record pointers
};

/**
 * @brief Structure for storing record pointers for a specific field value
 */
struct RecordPointerBlock
{
  vector<pair<int, int>> recordPointers; // Pairs of pageIndex and rowIndex
  int nextBlock;                         // For handling overflow, points to next block if none
};

/**
 * @brief Class to manage the secondary index structure
 */
class SecondaryIndex
{
private:
  string tableName;
  string columnName;
  int columnIndex;

  vector<IndexEntry> indexEntries;          // Sorted array of index entries
  vector<RecordPointerBlock> pointerBlocks; // Array of blocks containing record pointers

  /**
   * @brief Binary search to find the index entry for a given field value
   *
   * @param fieldValue Value to search for
   * @return int Index of the entry if found, -1 otherwise
   */
  int binarySearch(int fieldValue);

  /**
   * @brief Write index to disk
   */
  void writeIndex();

  /**
   * @brief Read index from disk
   */
  void readIndex();

  void externalSort(const string &filename);

public:
  /**
   * @brief Construct a new Secondary Index object
   *
   * @param tableName Name of the table being indexed
   * @param columnName Name of the column being indexed
   */
  SecondaryIndex(string tableName, string columnName);

  /**
   * @brief Create the index on the specified column
   *
   * @return true if index created successfully
   * @return false otherwise
   */
  bool createIndex();

  /**
   * @brief Search for records with a specific value
   *
   * @param value The value to search for
   * @return vector<pair<int, int>> Vector of (pageIndex, rowIndex) pairs
   */
  vector<pair<int, int>> search(int value);

  /**
   * @brief Search for records within a range of values
   *
   * @param lowerBound Lower bound value (inclusive)
   * @param upperBound Upper bound value (inclusive)
   * @return vector<pair<int, int>> Vector of (pageIndex, rowIndex) pairs
   */
  vector<pair<int, int>> rangeSearch(int lowerBound, int upperBound);

  /**
   * @brief Get the table name
   *
   * @return string The table name
   */
  string getTableName() const;

  /**
   * @brief Get the column name
   *
   * @return string The column name
   */
  string getColumnName() const;
};

#endif // SECONDARY_INDEX_H
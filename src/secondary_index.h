#ifndef SECONDARY_INDEX_H
#define SECONDARY_INDEX_H

#include "global.h"

/**
 * @brief Structure to represent an index entry with field value and metadata
 */
struct IndexEntry {
  int fieldValue;
  vector<string> blockPointers; // Names of block pointer files
  int blockCount;
  int recordCount;
};

/**
 * @brief Class to manage the secondary index structure with memory constraints
 */
class SecondaryIndex
{
private:
  string tableName;
  string columnName;
  int columnIndex;

  vector<IndexEntry> indexEntries; // Array of index entries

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

  /**
   * @brief External sort implementation for large data
   *
   * @param filename File to sort
   */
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
   * Uses memory-efficient approach with max 10 blocks in memory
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
  bool updateIndex(int newValue);
};

#endif // SECONDARY_INDEX_H


#include "global.h"
#include "secondary_index.h"

/**
 * @brief
 * SYNTAX: <result_table> <- SEARCH FROM table_name WHERE column_name operator value
 * Example: result <- SEARCH FROM employee WHERE salary > 50000
 */
bool syntacticParseSEARCH()
{
  logger.log("syntacticParseSEARCH");

  if (tokenizedQuery.size() != 8 || tokenizedQuery[1] != "<-" || tokenizedQuery[2] != "SEARCH" ||
      tokenizedQuery[3] != "FROM" || tokenizedQuery[5] != "WHERE")
  {
    cout << "SYNTAX ERROR" << endl;
    cout << "Correct syntax: <result_table> <- SEARCH FROM table_name WHERE column_name operator value" << endl;
    return false;
  }

  parsedQuery.queryType = SEARCH;
  parsedQuery.searchResultRelationName = tokenizedQuery[0];
  parsedQuery.searchRelationName = tokenizedQuery[4];
  parsedQuery.searchColumnName = tokenizedQuery[6];
  parsedQuery.searchOperator = tokenizedQuery[7];

  if (tokenizedQuery.size() > 8)
    parsedQuery.searchValue = stoi(tokenizedQuery[8]);
  else
    parsedQuery.searchValue = 0;

  return true;
}

bool semanticParseSEARCH()
{
  logger.log("semanticParseSEARCH");

  if (!tableCatalogue.isTable(parsedQuery.searchRelationName))
  {
    cout << "SEMANTIC ERROR: Table " << parsedQuery.searchRelationName << " doesn't exist" << endl;
    return false;
  }

  Table *table = tableCatalogue.getTable(parsedQuery.searchRelationName);
  if (!table->isColumn(parsedQuery.searchColumnName))
  {
    cout << "SEMANTIC ERROR: Column " << parsedQuery.searchColumnName << " doesn't exist in table " << parsedQuery.searchRelationName << endl;
    return false;
  }

  if (tableCatalogue.isTable(parsedQuery.searchResultRelationName))
  {
    cout << "SEMANTIC ERROR: Result table " << parsedQuery.searchResultRelationName << " already exists" << endl;
    return false;
  }

  // Validate operator
  string op = parsedQuery.searchOperator;
  if (op != "=" && op != "!=" && op != ">" && op != "<" && op != ">=" && op != "<=")
  {
    cout << "SEMANTIC ERROR: Invalid operator " << op << endl;
    return false;
  }

  return true;
}

void executeSEARCH()
{
  logger.log("executeSEARCH");

  string tableName = parsedQuery.searchRelationName;
  string columnName = parsedQuery.searchColumnName;
  string op = parsedQuery.searchOperator;
  int value = parsedQuery.searchValue;
  string resultTableName = parsedQuery.searchResultRelationName;

  // Get the table and information
  Table *table = tableCatalogue.getTable(tableName);
  int columnIndex = table->getColumnIndex(columnName);

  // Create a new result table with the same schema
  vector<string> columns = table->getColumnNames();
  Table *resultTable = new Table(resultTableName, columns);

  // Check if we have a secondary index for this column
  bool useIndex = false;
  SecondaryIndex *index = nullptr;

  // Check if a secondary index exists for this column
  // Assuming you have some way to check this, like:
  string indexPath = "../data/indices/" + tableName + "_" + columnName + "_index";
  ifstream indexFile(indexPath);
  if (indexFile.good())
  {
    useIndex = true;
    index = new SecondaryIndex(tableName, columnName);
    indexFile.close();

    cout << "Using secondary index for " << tableName << "." << columnName << endl;
  }
  else
  {
    cout << "No index found for " << tableName << "." << columnName << ", performing full table scan" << endl;
  }

  if (useIndex && (op == "=" || op == ">" || op == ">=" || op == "<" || op == "<="))
  {
    vector<pair<int, int>> relevantRecords;

    if (op == "=")
    {
      // Exact search using index
      relevantRecords = index->search(value);
    }
    else if (op == ">" || op == ">=" || op == "<" || op == "<=")
    {
      // Range search
      int lowerBound = INT_MIN;
      int upperBound = INT_MAX;

      if (op == ">" || op == ">=")
      {
        lowerBound = value;
        if (op == ">")
          lowerBound++; // Exclusive
      }
      else // op == "<" || op == "<="
      {
        upperBound = value;
        if (op == "<")
          upperBound--; // Exclusive
      }

      relevantRecords = index->rangeSearch(lowerBound, upperBound);
    }

    // Process each record pointed to by the index
    for (const auto &[blockIndex, rowIndex] : relevantRecords)
    {
      // Get the page
      Page page = bufferManager.getPage(tableName, blockIndex);

      // Get the row
      vector<int> row = page.getRow(rowIndex);

      // Add to result table
      resultTable->writeRow(row);
    }
  }
  else
  {
    // Perform a full table scan
    Cursor cursor(tableName, 0);
    vector<int> row = cursor.getNext();

    while (!row.empty())
    {
      // Check condition
      int fieldValue = row[columnIndex];
      bool matches = false;

      if (op == "=")
        matches = (fieldValue == value);
      else if (op == "!=")
        matches = (fieldValue != value);
      else if (op == ">")
        matches = (fieldValue > value);
      else if (op == "<")
        matches = (fieldValue < value);
      else if (op == ">=")
        matches = (fieldValue >= value);
      else if (op == "<=")
        matches = (fieldValue <= value);

      // Add matching row to result
      if (matches)
      {
        resultTable->writeRow(row);
      }

      // Get next row
      row = cursor.getNext();
    }
  }

  // Clean up index if we created one
  if (useIndex && index)
  {
    delete index;
  }

  // Add the result table to the catalogue
  tableCatalogue.insertTable(resultTable);

  cout << "Search operation complete. Result stored in table: " << resultTableName << endl;
  cout << "Number of rows in result: " << resultTable->rowCount << endl;
}

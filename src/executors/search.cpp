#include "global.h"
#include "secondary_index.h"
/**
 * @brief Syntax: <new_table> <- SEARCH FROM <table_name> WHERE <column_name> <operator> <value>
 *
 * This query searches for rows in a table where the specified column satisfies the condition
 * given by the operator and value. It uses a secondary index for efficient searching if available.
 */
bool syntacticParseSEARCH()
{
  logger.log("syntacticParseSEARCH");

  // Check if the query has the correct format
  if (tokenizedQuery.size() != 9 || tokenizedQuery[1] != "<-" || tokenizedQuery[3] != "FROM" || tokenizedQuery[5] != "WHERE")
  {
    cout << "SYNTAX ERROR" << endl;
    return false;
  }

  // Extract the search parameters
  parsedQuery.queryType = SEARCH;
  parsedQuery.searchResultRelationName = tokenizedQuery[0];
  parsedQuery.searchRelationName = tokenizedQuery[4];
  parsedQuery.searchColumnName = tokenizedQuery[6];

  // Parse the operator
  string op = tokenizedQuery[7];
  if (op == "<")
    parsedQuery.searchOperator = "<";
  else if (op == "<=")
    parsedQuery.searchOperator = "<=";
  else if (op == ">")
    parsedQuery.searchOperator = ">";
  else if (op == ">=")
    parsedQuery.searchOperator = ">=";
  else if (op == "==")
    parsedQuery.searchOperator = "==";
  else if (op == "!=")
    parsedQuery.searchOperator = "!=";
  else
  {
    cout << "SYNTAX ERROR: Invalid operator" << endl;
    return false;
  }

  // The last token is the value
  parsedQuery.searchValue = stoi(tokenizedQuery[8]);

  return true;
}

/**
 * @brief Semantic validation for the SEARCH query
 */
bool semanticParseSEARCH()
{
  logger.log("semanticParseSEARCH");

  // Check if the source table exists
  if (!tableCatalogue.isTable(parsedQuery.searchRelationName))
  {
    cout << "SEMANTIC ERROR: Source relation doesn't exist" << endl;
    return false;
  }

  // Check if the result table doesn't already exist
  if (tableCatalogue.isTable(parsedQuery.searchResultRelationName))
  {
    cout << "SEMANTIC ERROR: Result relation already exists" << endl;
    return false;
  }

  // Check if the column exists in the source table
  Table *sourceTable = tableCatalogue.getTable(parsedQuery.searchRelationName);
  if (!sourceTable->isColumn(parsedQuery.searchColumnName))
  {
    cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
    return false;
  }

  // Additionally, check if a secondary index file exists for this column
  string indexFileName = "../data/indices/" + parsedQuery.searchRelationName + "_" +
                         parsedQuery.searchColumnName + "_Indexfile_0";
  ifstream indexFile(indexFileName);
  if (!indexFile)
  {
    logger.log("No secondary index found for " + parsedQuery.searchRelationName + "." +
               parsedQuery.searchColumnName + ". Will perform linear scan.");
  }
  else
  {
    indexFile.close();
    logger.log("Secondary index found for " + parsedQuery.searchRelationName + "." +
               parsedQuery.searchColumnName + ". Will use indexed search.");
  }

  return true;
}

/**
 * @brief Execute the SEARCH query
 *
 * This function searches the table based on the specified condition.
 * If a secondary index exists for the column, it uses the index for efficient searching.
 * Otherwise, it performs a linear scan of the table.
 */
void executeSEARCH()
{
  logger.log("executeSEARCH");

  // Get the source table
  Table *sourceTable = tableCatalogue.getTable(parsedQuery.searchRelationName);
  vector<string> columns = sourceTable->getColumnNames();

  // Get the column index
  int columnIndex = sourceTable->getColumnIndex(parsedQuery.searchColumnName);
  int searchValue = parsedQuery.searchValue;
  string searchOperator = parsedQuery.searchOperator;

  // Create a new table with the same schema
  Table *resultTable = new Table(parsedQuery.searchResultRelationName, columns);

  // Check if a secondary index file exists for this column
  string indexFileName = "../data/indices/" + parsedQuery.searchRelationName + "_" +
                         parsedQuery.searchColumnName + "_Indexfile_0";
  ifstream indexFileCheck(indexFileName);
  bool indexExists = indexFileCheck.good();
  indexFileCheck.close();

  vector<pair<int, int>> matchingRecords;

  // If index exists, load and use it for the search
  if (indexExists)
  {
    cout<<("executeSEARCH: Using secondary index for search")<<endl;

    // Create a secondary index object for this column
    SecondaryIndex indexObj(parsedQuery.searchRelationName, parsedQuery.searchColumnName);

    if (searchOperator == "==")
    {
      // Exact match search
      matchingRecords = indexObj.search(searchValue);
    }
    else if (searchOperator == "<")
    {
      // Range search: all values less than searchValue
      matchingRecords = indexObj.rangeSearch(INT_MIN, searchValue - 1);
    }
    else if (searchOperator == "<=")
    {
      // Range search: all values less than or equal to searchValue
      matchingRecords = indexObj.rangeSearch(INT_MIN, searchValue);
    }
    else if (searchOperator == ">")
    {
      // Range search: all values greater than searchValue
      matchingRecords = indexObj.rangeSearch(searchValue + 1, INT_MAX);
    }
    else if (searchOperator == ">=")
    {
      // Range search: all values greater than or equal to searchValue
      matchingRecords = indexObj.rangeSearch(searchValue, INT_MAX);
    }
    else if (searchOperator == "!=")
    {
      // Not equal: combine two range searches
      vector<pair<int, int>> lowerRange = indexObj.rangeSearch(INT_MIN, searchValue - 1);
      vector<pair<int, int>> upperRange = indexObj.rangeSearch(searchValue + 1, INT_MAX);

      matchingRecords.insert(matchingRecords.end(), lowerRange.begin(), lowerRange.end());
      matchingRecords.insert(matchingRecords.end(), upperRange.begin(), upperRange.end());
    }

    // Process the matching records
    cout << "Rows found using index:" << endl;
    for (const auto &recordLocation : matchingRecords)
    {
      int pageNo = recordLocation.first;
      int recordNo = recordLocation.second;

      // Get the page
      Page page = bufferManager.getPage(parsedQuery.searchRelationName, pageNo);

      // Get the row and write it to the result table
      vector<int> row = page.getRow(recordNo);
      resultTable->writeRow<int>(row);
      
      // Print the row
      for (int i = 0; i < row.size(); i++)
      {
        cout << row[i];
        if (i < row.size() - 1)
        {
          cout << ", ";
        }
      }
      cout << endl;
    }
  }
  else
  {
    // No index available, perform a linear scan
    logger.log("executeSEARCH: No index available, performing linear scan");

    Cursor cursor = sourceTable->getCursor();
    vector<int> row;

    cout << "Rows found using linear scan:" << endl;
    // Read all rows from the source table
    while (true)
    {
      row = cursor.getNext();
      if (row.empty())
        break;

      // Check if the row matches the condition
      bool matches = false;
      int fieldValue = row[columnIndex];

      if (searchOperator == "==")
      {
        matches = (fieldValue == searchValue);
      }
      else if (searchOperator == "!=")
      {
        matches = (fieldValue != searchValue);
      }
      else if (searchOperator == "<")
      {
        matches = (fieldValue < searchValue);
      }
      else if (searchOperator == "<=")
      {
        matches = (fieldValue <= searchValue);
      }
      else if (searchOperator == ">")
      {
        matches = (fieldValue > searchValue);
      }
      else if (searchOperator == ">=")
      {
        matches = (fieldValue >= searchValue);
      }

      // If the row matches, add it to the result table
      if (matches)
      {
        resultTable->writeRow<int>(row);

        // Print the row
        for (int i = 0; i < row.size(); i++)
        {
          cout << row[i];
          if (i < row.size() - 1)
          {
            cout << ", ";
          }
        }
        cout << endl;
      }
    }
  }

  // Finalize the result table and add it to the table catalogue
  resultTable->blockify();
  tableCatalogue.insertTable(resultTable);

  // Print summary
  cout << "Search completed. Result table '" << parsedQuery.searchResultRelationName
       << "' created with " << resultTable->rowCount << " rows." << endl;
}
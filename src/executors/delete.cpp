#include "global.h"
#include "secondary_index.h"

/**
 * @brief Syntax: DELETE FROM <table_name> WHERE <column_name> <operator> <value>
 *
 * This query deletes rows from a table where the specified column satisfies the condition.
 * It uses secondary indices when available for efficiency.
 */
bool syntacticParseDELETE()
{
  logger.log("syntacticParseDELETE");

  // Check if the query has the correct format
  if (tokenizedQuery.size() != 7 || tokenizedQuery[0] != "DELETE" || tokenizedQuery[1] != "FROM" || tokenizedQuery[3] != "WHERE")
  {
    cout << "SYNTAX ERROR" << endl;
    return false;
  }

  // Extract the parameters
  parsedQuery.queryType = DELETE;
  parsedQuery.deleteRelationName = tokenizedQuery[2];
  parsedQuery.deleteColumnName = tokenizedQuery[4];

  // Parse the operator
  string op = tokenizedQuery[5];
  if (op == "<")
    parsedQuery.deleteOperator = "<";
  else if (op == "<=")
    parsedQuery.deleteOperator = "<=";
  else if (op == ">")
    parsedQuery.deleteOperator = ">";
  else if (op == ">=")
    parsedQuery.deleteOperator = ">=";
  else if (op == "==")
    parsedQuery.deleteOperator = "==";
  else if (op == "!=")
    parsedQuery.deleteOperator = "!=";
  else
  {
    cout << "SYNTAX ERROR: Invalid operator" << endl;
    return false;
  }

  // The last token is the value
  parsedQuery.deleteValue = stoi(tokenizedQuery[6]);

  return true;
}

/**
 * @brief Semantic validation for the DELETE query
 */
bool semanticParseDELETE()
{
  logger.log("semanticParseDELETE");

  // Check if the table exists
  if (!tableCatalogue.isTable(parsedQuery.deleteRelationName))
  {
    cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
    return false;
  }

  // Check if the column exists in the table
  Table *table = tableCatalogue.getTable(parsedQuery.deleteRelationName);
  if (!table->isColumn(parsedQuery.deleteColumnName))
  {
    cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
    return false;
  }

  // Check if a secondary index file exists for this column
  string indexFileName = "../data/indices/" + parsedQuery.deleteRelationName + "_" +
                         parsedQuery.deleteColumnName + "_Indexfile_0";
  ifstream indexFile(indexFileName);
  if (!indexFile)
  {
    logger.log("No secondary index found for " + parsedQuery.deleteRelationName + "." +
               parsedQuery.deleteColumnName + ". Will perform linear scan.");
  }
  else
  {
    indexFile.close();
    logger.log("Secondary index found for " + parsedQuery.deleteRelationName + "." +
               parsedQuery.deleteColumnName + ". Will use indexed search.");
  }

  return true;
}

/**
 * @brief Execute the DELETE query
 *
 * This function deletes rows from a table that match the specified condition.
 * It uses the approach of creating a new table with only the rows that don't match
 * the condition, and then replacing the original table with this new one.
 */
void executeDELETE()
{
  logger.log("executeDELETE");

  // // Get the source table
  // Table *sourceTable = tableCatalogue.getTable(parsedQuery.deleteRelationName);
  // vector<string> columns = sourceTable->getColumnNames();

  // // Get the column index
  // int columnIndex = sourceTable->getColumnIndex(parsedQuery.deleteColumnName);
  // int deleteValue = parsedQuery.deleteValue;
  // string deleteOperator = parsedQuery.deleteOperator;

  // // Create a temporary table to hold the non-deleted rows
  // string tempTableName = parsedQuery.deleteRelationName + "_temp";
  // Table *tempTable = new Table(tempTableName, columns);

  // // Check if a secondary index file exists for this column
  // string indexFileName = "../data/indices/" + parsedQuery.deleteRelationName + "_" +
  //                        parsedQuery.deleteColumnName + "_Indexfile_0";
  // ifstream indexFileCheck(indexFileName);
  // bool indexExists = indexFileCheck.good();
  // indexFileCheck.close();

  // int deletedCount = 0;
  // int totalRows = sourceTable->rowCount;

  // // If index exists, use it for efficient deletion
  // if (indexExists)
  // {
  //   logger.log("executeDELETE: Using secondary index for deletion");

  //   // Create a secondary index object for this column
  //   SecondaryIndex indexObj(parsedQuery.deleteRelationName, parsedQuery.deleteColumnName);

  //   // We need to find records that don't match the delete condition
  //   // Invert the operator to find records to keep
  //   // string invertedOperator;
  //   // if (deleteOperator == "==")
  //   //   invertedOperator = "!=";
  //   // else if (deleteOperator == "!=")
  //   //   invertedOperator = "==";
  //   // else if (deleteOperator == "<")
  //   //   invertedOperator = ">=";
  //   // else if (deleteOperator == "<=")
  //   //   invertedOperator = ">";
  //   // else if (deleteOperator == ">")
  //   //   invertedOperator = "<=";
  //   // else if (deleteOperator == ">=")
  //   //   invertedOperator = "<";

  //   // Set to track which rows we'll keep
  //   set<pair<int, int>> rowsToKeep;

  //   // Find rows that don't match the delete condition
  //   if (deleteOperator == "!=")
  //   {
  //     // Keep all rows where value != deleteValue
  //     vector<pair<int, int>> keepRows = indexObj.search(deleteValue);
  //     for (const auto &loc : keepRows)
  //     {
  //       rowsToKeep.insert(loc);
  //     }
  //   }
  //   else if (deleteOperator == "==")
  //   {
  //     // Keep all rows where value == deleteValue
  //     // Since this is the inverse of '!=', we need to exclude the exact value
  //     vector<pair<int, int>> lowerRange = indexObj.rangeSearch(INT_MIN, deleteValue - 1);
  //     vector<pair<int, int>> upperRange = indexObj.rangeSearch(deleteValue + 1, INT_MAX);

  //     for (const auto &loc : lowerRange)
  //       rowsToKeep.insert(loc);
  //     for (const auto &loc : upperRange)
  //       rowsToKeep.insert(loc);
  //   }
  //   else if (deleteOperator == ">=")
  //   {
  //     // Keep all rows where value >= deleteValue
  //     vector<pair<int, int>> keepRows = indexObj.rangeSearch(deleteValue, INT_MAX);
  //     for (const auto &loc : keepRows)
  //     {
  //       rowsToKeep.insert(loc);
  //     }
  //   }
  //   else if (deleteOperator == ">")
  //   {
  //     // Keep all rows where value > deleteValue
  //     vector<pair<int, int>> keepRows = indexObj.rangeSearch(deleteValue + 1, INT_MAX);
  //     for (const auto &loc : keepRows)
  //     {
  //       rowsToKeep.insert(loc);
  //     }
  //   }
  //   else if (deleteOperator == "<=")
  //   {
  //     // Keep all rows where value <= deleteValue
  //     vector<pair<int, int>> keepRows = indexObj.rangeSearch(INT_MIN, deleteValue);
  //     for (const auto &loc : keepRows)
  //     {
  //       rowsToKeep.insert(loc);
  //     }
  //   }
  //   else if (deleteOperator == "<")
  //   {
  //     // Keep all rows where value < deleteValue
  //     vector<pair<int, int>> keepRows = indexObj.rangeSearch(INT_MIN, deleteValue - 1);
  //     for (const auto &loc : keepRows)
  //     {
  //       rowsToKeep.insert(loc);
  //     }
  //   }

    

  //   // Now copy all rows that we want to keep to the temp table
  //   for (const auto &loc : rowsToKeep)
  //   {
  //     int pageNo = loc.first;
  //     int recordNo = loc.second;

  //     // Get the page and row
  //     Page page = bufferManager.getPage(parsedQuery.deleteRelationName, pageNo);
  //     vector<int> row = page.getRow(recordNo);

  //     // Add to temp table
  //     tempTable->writeRow<int>(row);
  //     for (int i = 0; i < row.size(); i++)
  //     {
  //       cout << row[i];
  //       if (i < row.size() - 1)
  //       {
  //         cout << ", ";
  //       }
  //     }
  //     cout << endl;
  //   }

  //   deletedCount = totalRows - rowsToKeep.size();
  // }
  // else
  // {
  //   // No index available, perform a linear scan
  //   logger.log("executeDELETE: No index available, performing linear scan");

  //   Cursor cursor = sourceTable->getCursor();
  //   vector<int> row;

  //   // Read all rows from the source table
  //   while (true)
  //   {
  //     row = cursor.getNext();
  //     if (row.empty())
  //       break;

  //     // Check if the row matches the deletion condition
  //     bool shouldDelete = false;
  //     int fieldValue = row[columnIndex];

  //     if (deleteOperator == "==")
  //     {
  //       shouldDelete = (fieldValue == deleteValue);
  //     }
  //     else if (deleteOperator == "!=")
  //     {
  //       shouldDelete = (fieldValue != deleteValue);
  //     }
  //     else if (deleteOperator == "<")
  //     {
  //       shouldDelete = (fieldValue < deleteValue);
  //     }
  //     else if (deleteOperator == "<=")
  //     {
  //       shouldDelete = (fieldValue <= deleteValue);
  //     }
  //     else if (deleteOperator == ">")
  //     {
  //       shouldDelete = (fieldValue > deleteValue);
  //     }
  //     else if (deleteOperator == ">=")
  //     {
  //       shouldDelete = (fieldValue >= deleteValue);
  //     }

  //     // If the row should not be deleted, add it to the temp table
  //     if (!shouldDelete)
  //     {
  //       tempTable->writeRow<int>(row);
  //     }
  //     else
  //     {
  //       deletedCount++;
  //     }
  //   }
  // }

  // // Finalize the temp table
  // tempTable->blockify();
  // tableCatalogue.insertTable(tempTable);

  // // Now replace the original table with the temp table

  // // First, drop the original table
  // tableCatalogue.deleteTable(parsedQuery.deleteRelationName);

  // // Then rename the temp table to the original name
  // Table *newTable = new Table(parsedQuery.deleteRelationName, columns);

  // // Copy data from temp table to new table
  // Cursor tempCursor = tempTable->getCursor();
  // vector<int> tempRow;

  // while (true)
  // {
  //   tempRow = tempCursor.getNext();
  //   if (tempRow.empty())
  //     break;

  //   newTable->writeRow<int>(tempRow);
  // }

  // // Finalize the new table
  // newTable->blockify();
  // tableCatalogue.insertTable(newTable);

  // // Delete the temp table
  // tableCatalogue.deleteTable(tempTableName);

  // // Now recreate the secondary index for the new table if it existed
  // if (indexExists)
  // {
  //   SecondaryIndex newIndex(parsedQuery.deleteRelationName, parsedQuery.deleteColumnName);
  //   newIndex.createIndex();
  // }

  // bufferManager.clearPool();

  // // Print summary
  // if (deletedCount > 0)
  // {
  //   cout << "Deleted " << deletedCount << " rows from table '" << parsedQuery.deleteRelationName << "'." << endl;
  // }
  // else
  // {
  //   cout << "No rows matched the deletion condition." << endl;
  // }
}





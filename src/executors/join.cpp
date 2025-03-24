#include "global.h"
/**
 * @brief 
 * SYNTAX: R <- JOIN relation_name1, relation_name2 ON column_name1 , column_name2
 */
bool syntacticParseJOIN()
{
    logger.log("syntacticParseJOIN");
    if (tokenizedQuery.size() != 8 || tokenizedQuery[5] != "ON")
    {
        cout << "SYNTAC ERROR" << endl;
        cout<< "tokenizedQuery.size() "<<tokenizedQuery.size()<<endl;
        return false;
    }
    parsedQuery.queryType = JOIN;
    parsedQuery.joinResultRelationName = tokenizedQuery[0];
    parsedQuery.joinFirstRelationName = tokenizedQuery[3];
    parsedQuery.joinSecondRelationName = tokenizedQuery[4];
    parsedQuery.joinFirstColumnName = tokenizedQuery[6];
    parsedQuery.joinSecondColumnName = tokenizedQuery[7];

    // string binaryOperator = tokenizedQuery[7];
    // if (binaryOperator == "<")
    //     parsedQuery.joinBinaryOperator = LESS_THAN;
    // else if (binaryOperator == ">")
    //     parsedQuery.joinBinaryOperator = GREATER_THAN;
    // else if (binaryOperator == ">=" || binaryOperator == "=>")
    //     parsedQuery.joinBinaryOperator = GEQ;
    // else if (binaryOperator == "<=" || binaryOperator == "=<")
    //     parsedQuery.joinBinaryOperator = LEQ;
    // else if (binaryOperator == "==")
    //     parsedQuery.joinBinaryOperator = EQUAL;
    // else if (binaryOperator == "!=")
    //     parsedQuery.joinBinaryOperator = NOT_EQUAL;
    // else
    // {
    //     cout << "SYNTAX ERROR" << endl;
    //     return false;
    // }
    return true;
}

bool semanticParseJOIN()
{
    logger.log("semanticParseJOIN");

    if (tableCatalogue.isTable(parsedQuery.joinResultRelationName))
    {
        cout << "SEMANTIC ERROR: Resultant relation already exists" << endl;
        return false;
    }

    if (!tableCatalogue.isTable(parsedQuery.joinFirstRelationName) || !tableCatalogue.isTable(parsedQuery.joinSecondRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.joinFirstColumnName, parsedQuery.joinFirstRelationName) || !tableCatalogue.isColumnFromTable(parsedQuery.joinSecondColumnName, parsedQuery.joinSecondRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }
    return true;
}

#include <unordered_map>
#include <vector>

int hashFunction(int key, int num_of_partitions) {
    return hash<int>{}(key) % num_of_partitions; // Better hashing to reduce collisions
}

void executeJOIN() {
    logger.log("executeJOIN");

    int num_of_partitions = 32; 

    Table *table1 = tableCatalogue.getTable(parsedQuery.joinFirstRelationName);
    Table *table2 = tableCatalogue.getTable(parsedQuery.joinSecondRelationName);

    // Get join column indices
    int column1Index = table1->getColumnIndex(parsedQuery.joinFirstColumnName);
    int column2Index = table2->getColumnIndex(parsedQuery.joinSecondColumnName);

    // Generate resultant table column names (all columns from both tables)
    vector<string> columnNames = table1->columns;
    columnNames.insert(columnNames.end(), table2->columns.begin(), table2->columns.end());

    // Create result table
    Table *resultantTable = new Table(parsedQuery.joinResultRelationName, columnNames);

    // Cursor for table1
    Cursor cursor1 = table1->getCursor();

    // Hash table for table1 (assuming table1 is smaller)
    unordered_map<int, vector<vector<int>>> hashTable;

    // Build phase: Store table1 rows in the hash table
    while (true) {
        vector<int> row = cursor1.getNext();
        if (row.empty()) break;

        int key = row[column1Index];
        int partition = hashFunction(key, num_of_partitions);
        hashTable[partition].push_back(row);
    }

    Cursor cursor2 = table2->getCursor();

    // Probe phase: Stream table2 and find matches
    while (true) {
        vector<int> row = cursor2.getNext();
        if (row.empty()) break;

        int key = row[column2Index];
        int partition = hashFunction(key, num_of_partitions);

        // Check if this partition exists in hashTable
        if (hashTable.find(partition) != hashTable.end()) {
            for (auto &row1 : hashTable[partition]) {
                // Ensure actual key match (avoid false positives from hash collisions)
                if (row1[column1Index] == key) {
                    vector<int> newRow = row1;
                    newRow.insert(newRow.end(), row.begin(), row.end()); // Append full row2
                    resultantTable->writeRow<int>(newRow);
                }
            }
        }
    }
    resultantTable->blockify();
    tableCatalogue.insertTable(resultantTable);
    return;
}

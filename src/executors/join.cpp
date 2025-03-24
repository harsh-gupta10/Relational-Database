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

int hashFunction(int key,int num_of_partitions)
{
    return key%num_of_partitions;
}

void executeJOIN()
{
    logger.log("executeJOIN");
    // Arbitrary, can be changed
    int num_of_partitions=32;
    Table *table1 = tableCatalogue.getTable(parsedQuery.joinFirstRelationName);
    Table *table2 = tableCatalogue.getTable(parsedQuery.joinSecondRelationName);
    // Get the columns to be joined
    int column1Index = table1->getColumnIndex(parsedQuery.joinFirstColumnName);
    int column2Index = table2->getColumnIndex(parsedQuery.joinSecondColumnName);
    // Generate new column names for the resultant table(columns of table 1 followed by columns of table 2) except the columns to be joined
    vector<string> columnNames;
    columnNames.insert(columnNames.end(), table1->columns.begin(), table1->columns.end());
    columnNames.insert(columnNames.end(), table2->columns.begin(), table2->columns.end());
    // Create new table
    Table *resultantTable = new Table(parsedQuery.joinResultRelationName, columnNames);
    // Get cursors for both tables
    Cursor cursor=table1->getCursor();
    Cursor cursor2=table2->getCursor();
    // Hashing for table 1
    unordered_map<int,vector<vector<int>>> hashTable;
    while(true)
    {
        vector<int> row = cursor.getNext();
        if(row.empty())
        {
            break;
        }
        int key=row[column1Index];
        int partition=hashFunction(key,num_of_partitions);
        hashTable[partition].push_back(row);
    }
    // Hashing for table 2
    unordered_map<int,vector<vector<int>>> hashTable2;
    while(true)
    {
        vector<int> row = cursor2.getNext();
        if(row.empty())
        {
            break;
        }
        int key=row[column2Index];
        int partition=hashFunction(key,num_of_partitions);
        hashTable2[partition].push_back(row);
    }
    // Join the tables
    for(int i=0;i<num_of_partitions;i++)
    {
        for(auto row1:hashTable[i])
        {
            for(auto row2:hashTable2[i])
            {
                vector<int> newRow;
                newRow.insert(newRow.end(),row1.begin(),row1.end());
                newRow.insert(newRow.end(),row2.begin(),row2.end());
                resultantTable->writeRow<int>(newRow);
            }
        }
    }
    // Blockify the resultant table
    resultantTable->blockify();
    // Add the table to the table catalogue
    tableCatalogue.insertTable(resultantTable);
    return;
}
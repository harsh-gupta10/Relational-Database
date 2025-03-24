#include "global.h"

// enum QueryType { GROUPBY };

/**
 * @brief
 * SYNTAX: Result <- GROUP BY <attribute1> FROM <table> 
 *         HAVING <Aggregate-Func1(attribute2)> <bin-op> <value> 
 *         RETURN <Aggregate-Func2(attribute3)>
 */

bool syntacticParseGROUPBY() {
    logger.log("syntacticParseGROUPBY");

    // Expected token order for:
    // Result <- GROUP BY DepartmentID FROM Groupby HAVING AVG(Salary) > 50000 RETURN MAX(Salary)
    // Token indices:
    //  0: Result
    //  1: <- 
    //  2: GROUP
    //  3: BY
    //  4: DepartmentID
    //  5: FROM
    //  6: Groupby
    //  7: HAVING
    //  8: AVG(Salary)
    //  9: >
    // 10: 50000
    // 11: RETURN
    // 12: MAX(Salary)
    if (tokenizedQuery.size() != 13 || tokenizedQuery[1] != "<-" ||
        tokenizedQuery[2] != "GROUP" || tokenizedQuery[3] != "BY" ||
        tokenizedQuery[5] != "FROM" || tokenizedQuery[7] != "HAVING" ||
        tokenizedQuery[11] != "RETURN") 
    {
        cout << "SYNTAX ERROR: Invalid GROUP BY query format." << endl;
        return false;
    }

    parsedQuery.queryType = GROUPBY;

    // Extract basic components
    parsedQuery.groupByResultRelationName = tokenizedQuery[0];  // Result table name
    parsedQuery.groupByAttribute = tokenizedQuery[4];           // Attribute to group by
    parsedQuery.groupByTableName = tokenizedQuery[6];           // Source table name

    // Parse HAVING clause (token 8, 9, 10)
    string havingClause = tokenizedQuery[8];  // e.g., "AVG(Salary)"
    size_t openParen = havingClause.find('(');
    size_t closeParen = havingClause.find(')');
    if (openParen == string::npos || closeParen == string::npos || closeParen <= openParen + 1) {
        cout << "SYNTAX ERROR: Invalid HAVING clause format." << endl;
        return false;
    }
    parsedQuery.havingAggregateFunc = havingClause.substr(0, openParen);  // e.g., "AVG"
    parsedQuery.havingAttribute = havingClause.substr(openParen + 1, closeParen - openParen - 1);  // e.g., "Salary"
    
    parsedQuery.havingOperator = tokenizedQuery[9];  // e.g., ">"
    try {
        parsedQuery.havingValue = stoi(tokenizedQuery[10]);  // e.g., 50000
    } catch (invalid_argument &e) {
        cout << "SYNTAX ERROR: Invalid HAVING value." << endl;
        return false;
    }

    // Parse RETURN clause (token 12)
    string returnClause = tokenizedQuery[12];  // e.g., "MAX(Salary)"
    openParen = returnClause.find('(');
    closeParen = returnClause.find(')');
    if (openParen == string::npos || closeParen == string::npos || closeParen <= openParen + 1) {
        cout << "SYNTAX ERROR: Invalid RETURN clause format." << endl;
        return false;
    }
    parsedQuery.returnAggregateFunc = returnClause.substr(0, openParen);  // e.g., "MAX"
    parsedQuery.returnAttribute = returnClause.substr(openParen + 1, closeParen - openParen - 1);  // e.g., "Salary"

    return true;
}

bool semanticParseGroupBy() {
    logger.log("semanticParseGROUPBY");

    if (tableCatalogue.isTable(parsedQuery.groupByResultRelationName)) {
        cout << "SEMANTIC ERROR: Resultant table already exists" << endl;
        return false;
    }

    if (!tableCatalogue.isTable(parsedQuery.groupByTableName)) {
        cout << "SEMANTIC ERROR: Table doesn't exist" << endl;
        return false;
    }

    Table *table = tableCatalogue.getTable(parsedQuery.groupByTableName);

    if (!table->isColumn(parsedQuery.groupByAttribute) ||
        !table->isColumn(parsedQuery.havingAttribute)) {
        cout << "SEMANTIC ERROR: Attribute doesn't exist in the table" << endl;
        return false;
    }

    return true;
}
#include <unordered_map>
#include <functional>
#include <numeric>
#include <cmath>

bool compare(int val1, const string &op, int val2) {
    if (op == "==") return val1 == val2;
    if (op == "!=") return val1 != val2;
    if (op == "<")  return val1 < val2;
    if (op == "<=") return val1 <= val2;
    if (op == ">")  return val1 > val2;
    if (op == ">=") return val1 >= val2;
    return false;
}

void executeGroupBy() {
    logger.log("executeGROUPBY");

    Table *table = tableCatalogue.getTable(parsedQuery.groupByTableName);
    int groupByIndex = table->getColumnIndex(parsedQuery.groupByAttribute);
    int havingIndex = table->getColumnIndex(parsedQuery.havingAttribute);
    int returnIndex = table->getColumnIndex(parsedQuery.havingAttribute);

    unordered_map<int, vector<vector<int>>> groups;

    // Cursor for table
    Cursor cursor = table->getCursor();

    // Grouping Phase
    while (true) {
        vector<int> row = cursor.getNext();
        if (row.empty()) break;

        int key = row[groupByIndex];
        groups[key].push_back(row);
    }

    // Create result table
    vector<string> columnNames = {parsedQuery.groupByAttribute, parsedQuery.returnAggregateFunc + "(" + parsedQuery.havingAttribute + ")"};
    Table *resultantTable = new Table(parsedQuery.groupByResultRelationName, columnNames);

    // Aggregation and filtering
    for (auto &group : groups) {
        int groupKey = group.first;
        vector<vector<int>> rows = group.second;

        // Aggregation for HAVING clause
        int havingValue = 0;
        if (parsedQuery.havingAggregateFunc == "SUM") {
            havingValue = accumulate(rows.begin(), rows.end(), 0, [&](int sum, const vector<int> &row) {
                return sum + row[havingIndex];
            });
        } else if (parsedQuery.havingAggregateFunc == "COUNT") {
            havingValue = rows.size();
        } else if (parsedQuery.havingAggregateFunc == "AVG") {
            havingValue = accumulate(rows.begin(), rows.end(), 0, [&](int sum, const vector<int> &row) {
                return sum + row[havingIndex];
            }) / rows.size();
        } else if (parsedQuery.havingAggregateFunc == "MAX") {
            havingValue = numeric_limits<int>::min();
            for (const auto &row : rows) {
                havingValue = max(havingValue, row[havingIndex]);
            }
        } else if (parsedQuery.havingAggregateFunc == "MIN") {
            havingValue = numeric_limits<int>::max();
            for (const auto &row : rows) {
                havingValue = min(havingValue, row[havingIndex]);
            }
        }

        // Apply HAVING condition
        if (!compare(havingValue, parsedQuery.havingOperator, parsedQuery.havingValue)) {
            continue;
        }

        // Aggregation for RETURN clause
        int returnValue = 0;
        if (parsedQuery.returnAggregateFunc == "SUM") {
            returnValue = accumulate(rows.begin(), rows.end(), 0, [&](int sum, const vector<int> &row) {
                return sum + row[returnIndex];
            });
        } else if (parsedQuery.returnAggregateFunc == "COUNT") {
            returnValue = rows.size();
        } else if (parsedQuery.returnAggregateFunc == "AVG") {
            returnValue = accumulate(rows.begin(), rows.end(), 0, [&](int sum, const vector<int> &row) {
                return sum + row[returnIndex];
            }) / rows.size();
        } else if (parsedQuery.returnAggregateFunc == "MAX") {
            returnValue = numeric_limits<int>::min();
            for (const auto &row : rows) {
                returnValue = max(returnValue, row[returnIndex]);
            }
        } else if (parsedQuery.returnAggregateFunc == "MIN") {
            returnValue = numeric_limits<int>::max();
            for (const auto &row : rows) {
                returnValue = min(returnValue, row[returnIndex]);
            }
        }

        // Add row to result table
        vector<int> resultRow = {groupKey, returnValue};
        resultantTable->writeRow<int>(resultRow);
    }

    resultantTable->blockify();
    tableCatalogue.insertTable(resultantTable);
}

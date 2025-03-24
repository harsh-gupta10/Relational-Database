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
bool compareRows(const vector<int>& row1, const vector<int>& row2) {
    return row1[0] < row2[0]; // Sort based on the first attribute (DepartmentID)
}

void executeGroupBy() {
    logger.log("executeGROUPBY");

    // Get the table on which GROUP BY is to be performed.
    Table *table = tableCatalogue.getTable(parsedQuery.groupByTableName);
    int groupByIndex = table->getColumnIndex(parsedQuery.groupByAttribute);
    // For HAVING and RETURN, we assume the attribute is the same.
    int havingIndex = table->getColumnIndex(parsedQuery.havingAttribute);
    int returnIndex = table->getColumnIndex(parsedQuery.returnAttribute);

    // Grouping Phase: group rows by the groupBy attribute.
    unordered_map<int, vector<vector<int>>> groups;
    Cursor cursor = table->getCursor();

    while (true) {
        vector<int> row = cursor.getNext();
        if (row.empty()) break;

        int key = row[groupByIndex];
        groups[key].push_back(row);
    }

    // Prepare a vector for result rows. Each row is a vector<int> where:
    // - index 0: the groupBy attribute (e.g., DepartmentID)
    // - index 1: the aggregated value from the RETURN clause
    vector<vector<int>> resultRows;

    // Aggregation and Filtering Phase
    for (auto &group : groups) {
        int groupKey = group.first;
        vector<vector<int>> rows = group.second;

        // Compute aggregation for HAVING clause
        int havingAggValue = 0;
        if (parsedQuery.havingAggregateFunc == "SUM") {
            havingAggValue = accumulate(rows.begin(), rows.end(), 0,
                [&](int sum, const vector<int> &row) { return sum + row[havingIndex]; });
        } else if (parsedQuery.havingAggregateFunc == "COUNT") {
            havingAggValue = rows.size();
        } else if (parsedQuery.havingAggregateFunc == "AVG") {
            havingAggValue = accumulate(rows.begin(), rows.end(), 0,
                [&](int sum, const vector<int> &row) { return sum + row[havingIndex]; }) / rows.size();
        } else if (parsedQuery.havingAggregateFunc == "MAX") {
            havingAggValue = numeric_limits<int>::min();
            for (const auto &row : rows)
                havingAggValue = max(havingAggValue, row[havingIndex]);
        } else if (parsedQuery.havingAggregateFunc == "MIN") {
            havingAggValue = numeric_limits<int>::max();
            for (const auto &row : rows)
                havingAggValue = min(havingAggValue, row[havingIndex]);
        }

        // Apply HAVING condition
        if (!compare(havingAggValue, parsedQuery.havingOperator, parsedQuery.havingValue))
            continue;

        // Compute aggregation for RETURN clause
        int returnAggValue = 0;
        if (parsedQuery.returnAggregateFunc == "SUM") {
            returnAggValue = accumulate(rows.begin(), rows.end(), 0,
                [&](int sum, const vector<int> &row) { return sum + row[returnIndex]; });
        } else if (parsedQuery.returnAggregateFunc == "COUNT") {
            returnAggValue = rows.size();
        } else if (parsedQuery.returnAggregateFunc == "AVG") {
            returnAggValue = accumulate(rows.begin(), rows.end(), 0,
                [&](int sum, const vector<int> &row) { return sum + row[returnIndex]; }) / rows.size();
        } else if (parsedQuery.returnAggregateFunc == "MAX") {
            returnAggValue = numeric_limits<int>::min();
            for (const auto &row : rows)
                returnAggValue = max(returnAggValue, row[returnIndex]);
        } else if (parsedQuery.returnAggregateFunc == "MIN") {
            returnAggValue = numeric_limits<int>::max();
            for (const auto &row : rows)
                returnAggValue = min(returnAggValue, row[returnIndex]);
        }

        // Store the result row: group key and aggregated return value.
        resultRows.push_back({groupKey, returnAggValue});
    }

    // Sort the result rows on the groupBy attribute (first column)
    sort(resultRows.begin(), resultRows.end(), compareRows);

    // Create the resultant table with the proper column names.
    vector<string> columnNames = { parsedQuery.groupByAttribute, parsedQuery.returnAggregateFunc + "(" + parsedQuery.returnAttribute + ")" };
    Table *resultantTable = new Table(parsedQuery.groupByResultRelationName, columnNames);

    // Write the sorted rows into the resultant table.
    for (const auto &row : resultRows) {
        resultantTable->writeRow<int>(row);
    }
    resultantTable->blockify();
    tableCatalogue.insertTable(resultantTable);
}
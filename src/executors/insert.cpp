#include "global.h"

//Syntax :  INSERT INTO table_name ( col1 = val1, col2 = val2, col3 = val3 … ) 

bool syntacticParseINSERT()
{
    logger.log("syntacticParseINSERT");
    if (tokenizedQuery.size() < 8 || tokenizedQuery[2] != "INTO" || tokenizedQuery[4] != "(" || tokenizedQuery[tokenizedQuery.size() - 1] != ")")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = INSERT;
    parsedQuery.insertRelationName = tokenizedQuery[1];
    parsedQuery.insertColumnName = tokenizedQuery[4];
    return true;
}




bool semanticParseINSERT()
{
    logger.log("semanticParseINSERT");
    
    return true;
}

void executeINSERT()
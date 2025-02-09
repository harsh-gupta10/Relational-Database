#include<matrix.h>
/**
 * @brief 
 * SYNTAX: CROSSTRANSPOSE <matrix_name1> <matrix_name2> 
 */


bool syntacticParseCROSSTRANSPOSEMATRIX()
{
    logger.log("syntacticParseCROSSTRANSPOSEMATRIX");
    if (tokenizedQuery.size() != 4)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = CROSSTRANSPOSE;
    parsedQuery.crossTransposeMatrixName1 = tokenizedQuery[1]; // Assuming the matrix name is the third token
    parsedQuery.crossTransposeMatrixName2 = tokenizedQuery[2]; // Assuming the matrix name is the third token
    return true;
}
bool semanticParseCROSSTRANSPOSEMATRIX()
{
    logger.log("semanticParseCROSSTRANSPOSEMATRIX");
    string filePath1 = "../data/" + parsedQuery.crossTransposeMatrixName1; // No  .csv here
    string filePath2 = "../data/" + parsedQuery.crossTransposeMatrixName2; // No  .csv here
    if (isFileExists(filePath1) && isFileExists(filePath2))
    {
        return true;
    }
    cout << "SEMANTIC ERROR: Data file doesn't exist" << endl;
    return false;
}
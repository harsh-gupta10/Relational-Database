#include "matrix.h"
/**
 * @brief 
 * SYNTAX: EXPORT MATRIX <matrix_name> 
 */


bool syntacticParseEXPORTMATRIX()
{
    logger.log("syntacticParseEXPORTMATRIX");
    if (tokenizedQuery.size() != 3)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = EXPORT_MATRIX;
    parsedQuery.exportMatrixName = tokenizedQuery[2]; // Assuming the matrix name is the third token
    return true;
}

bool semanticParseEXPORTMATRIX()
{
    logger.log("semanticParseEXPORTMATRIX");
    string filePath = "../data/" + parsedQuery.exportMatrixName; // No  .csv here
    if (isFileExists(filePath))
    {
        return true;
    }
    cout << "SEMANTIC ERROR: Data file doesn't exist" << endl;
    return false;
}

void executeEXPORTMATRIX()
{
    logger.log("executeEXPORTMATRIX");
    Matrix *matrix = new Matrix(parsedQuery.exportMatrixName);
    string tempFilePath = "../data/temp/" + parsedQuery.rotateMatrixName + "_page_0.txt";
    string originalFilePath = "../data/" + parsedQuery.rotateMatrixName + ".csv";

    ifstream tempFile(tempFilePath);
    string filePath = tempFile.is_open() ? tempFilePath : originalFilePath; // ✅ Prioritize temp file
    if (matrix->loadAndPartition(filePath))
    {
        matrix->exportMatrix();
    }
    else
    {
        cout << "ERROR: Failed to load matrix from file." << endl;
    }
}
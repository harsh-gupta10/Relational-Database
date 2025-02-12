#include "matrix.h"
#include <fstream>

/**
 * @brief
 * SYNTAX: CHECKANTISYM matrix_name
 */

bool syntacticParseCheckAntiSymmetric()
{
    logger.log("syntacticParseCheckAntiSymmetric");
    
    if (tokenizedQuery.size() != 3)
    {
        cout << "SYNTAX ERROR: Invalid number of arguments." << endl;
        return false;
    }
    
    parsedQuery.queryType = CHECKANTISYM;
    parsedQuery.checkAntiSymmetricMatrixName1 = tokenizedQuery[1];
    parsedQuery.checkAntiSymmetricMatrixName2 = tokenizedQuery[2];
    return true;
}

bool semanticParseCheckAntiSymmetric()
{
    logger.log("semanticParseCheckAntiSymmetric");
    
    string filePath1 = "../data/" + parsedQuery.checkAntiSymmetricMatrixName1 ;
    string filePath2 = "../data/" + parsedQuery.checkAntiSymmetricMatrixName2 ;
    
    if (isFileExists(filePath1) && isFileExists(filePath2))
    {
        return true;
    }
    
    cout << "SEMANTIC ERROR: One or both matrix files do not exist." << endl;
    return false;
}

void executeCheckAntiSymmetric()
{
    logger.log("executeCheckAntiSymmetric");
    
    // Create Matrix objects
    Matrix matrix1(parsedQuery.checkAntiSymmetricMatrixName1);
    Matrix matrix2(parsedQuery.checkAntiSymmetricMatrixName2);
    
    // Load and partition both matrices
    if (!matrix1.loadAndPartition("../data/" + parsedQuery.checkAntiSymmetricMatrixName1 + ".csv") ||
        !matrix2.loadAndPartition("../data/" + parsedQuery.checkAntiSymmetricMatrixName2 + ".csv"))
    {
        cout << "ERROR: Failed to load and partition matrices." << endl;
        return;
    }
    
    // Check if matrices have same dimensions
    if (matrix1.matrixSize != matrix2.matrixSize)
    {
        cout << "ERROR: Matrices must have the same dimensions for antisymmetry check." << endl;
        return;
    }
    
    // Perform anti-symmetric check using block-based approach
    bool isAntiSymmetric = matrix1.checkAntiSymmetric(matrix2);
    
    cout << (isAntiSymmetric ? "True" : "False") << endl;
}
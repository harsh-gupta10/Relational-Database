#include "matrix.h"

/**
 * @brief
 * SYNTAX: ROTATE_MATRIX matrix_name
 */

bool syntacticParseROTATEMATRIX()
{
  logger.log("syntacticParseROTATEMATRIX");
  if (tokenizedQuery.size() != 2)
  {
    cout << "SYNTAX ERROR" << endl;
    return false;
  }
  parsedQuery.queryType = ROTATE_MATRIX;
  parsedQuery.rotateMatrixName = tokenizedQuery[1]; // Assuming the matrix name is the third token
  return true;
}

bool semanticParseROTATEMATRIX()
{
  logger.log("semanticParseROTATEMATRIX");
  string filePath = "../data/" + parsedQuery.rotateMatrixName; // No  .csv here
  if (isFileExists(filePath))
  {
    return true;
  }
  cout << "SEMANTIC ERROR: Data file doesn't exist" << endl;
  return false;
}


void executeROTATEMATRIX()
{
    logger.log("executeROTATEMATRIX");
    Matrix *matrix = new Matrix(parsedQuery.rotateMatrixName);

    // ✅ First, check if rotated matrix already exists in temp
    string tempFilePath = "../data/temp/" + parsedQuery.rotateMatrixName + "_page_0.txt";
    string originalFilePath = "../data/" + parsedQuery.rotateMatrixName + ".csv";

    ifstream tempFile(tempFilePath);
    string filePath = tempFile.is_open() ? tempFilePath : originalFilePath; // ✅ Prioritize temp files

    if (matrix->loadAndPartition(filePath))
    {
        matrix->rotate();  // ✅ Rotate the matrix

        // ✅ Save rotated matrix back to temp files
        // matrix->save("../data/temp/");  
    }
    else
    {
        cout << "ERROR: Failed to load matrix from file." << endl;
    }
}




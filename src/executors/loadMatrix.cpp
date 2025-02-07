// #include "global.h"
#include "matrix.h"

/**
 * @brief
 * SYNTAX: LOAD MATRIX matrix_name
 */
bool syntacticParseLOADMATRIX()
{
  logger.log("syntacticParseLOADMATRIX");
  if (tokenizedQuery.size() != 3)
  {
    cout << "SYNTAX ERROR" << endl;
    return false;
  }
  parsedQuery.queryType = LOAD_MATRIX;
  parsedQuery.loadMatrixName = tokenizedQuery[2]; // Assuming the matrix name is the third token
  return true;
}

bool semanticParseLOADMATRIX()
{
  logger.log("semanticParseLOADMATRIX");
  string filePath = "../data/" + parsedQuery.loadMatrixName; // No .csv here
  if (isFileExists(filePath))
  {
    return true;
  }
  cout << "SEMANTIC ERROR: Data file doesn't exist" << endl;
  return false;
}

void executeLOADMATRIX()
{
  logger.log("executeLOADMATRIX");
  string filePath = "../data/" + parsedQuery.loadMatrixName + ".csv"; // Load from ../data
  Matrix *matrix = new Matrix(parsedQuery.loadMatrixName, filePath); // Updated constructor call
  if (matrix->load(filePath))
  {
    // Logic to save pages in ../data/temp should be implemented here
    cout << "Loaded Matrix. Row Count: " << matrix->rowCount << " Column Count: " << matrix->columnCount << endl;
  }
  else
  {
    cout << "ERROR: Failed to load matrix from file." << endl;
  }
}

#include "matrix.h"
#include <fstream>
#include <sstream>
#include <iostream> // Include for debugging output


/**
 * @brief
 * SYNTAX: PRINT MATRIX matrix_name
 */

bool syntacticParsePRINTMATRIX()
{
  logger.log("syntacticParsePRINTMATRIX");
  if (tokenizedQuery.size() != 3)
  {
    cout << "SYNTAX ERROR" << endl;
    return false;
  }
  parsedQuery.queryType = PRINT_MATRIX;
  parsedQuery.printMatrixName = tokenizedQuery[2]; // Assuming the matrix name is the third token
  return true;
}

bool semanticParsePRINTMATRIX()
{
  logger.log("semanticParsePRINTMATRIX");
  string filePath = "../data/" + parsedQuery.printMatrixName; // No .csv here
  if (isFileExists(filePath))
  {
    return true;
  }
  cout << "SEMANTIC ERROR: Data file doesn't exist" << endl;
  return false;
}

void executePRINTMATRIX()
{
  logger.log("executePRINTMATRIX");
  Matrix *matrix = new Matrix(parsedQuery.printMatrixName);
  string filePath = "../data/" + parsedQuery.printMatrixName + ".csv"; // Load from ../data
  if (matrix->load(filePath))
  {
    // Logic to save pages in ../data/temp should be implemented here
    // cout << "Loaded Matrix. Row Count: " << matrix->rowCount << " Column Count: " << matrix->columnCount << endl;
    matrix->print();
  }
  else
  {
    cout << "ERROR: Failed to load matrix from file." << endl;
  }
}
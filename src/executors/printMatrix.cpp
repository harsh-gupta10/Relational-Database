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

    // ✅ Load from temp folder if it exists
    string tempFilePath = "../data/temp/" + parsedQuery.printMatrixName + "_page_0.txt";
    string originalFilePath = "../data/" + parsedQuery.printMatrixName + ".csv";

    ifstream tempFile(tempFilePath);
    string filePath = tempFile.is_open() ? tempFilePath : originalFilePath; // ✅ Prioritize temp files

    if (matrix->loadAndPartition(filePath))
    {
        matrix->print(); // ✅ Print rotated matrix if temp files exist
    }
    else
    {
        cout << "ERROR: Failed to load matrix from file." << endl;
    }
}

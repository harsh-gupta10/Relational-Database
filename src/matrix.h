#ifndef MATRIX_H
#define MATRIX_H

#include "global.h"

class Matrix
{
public:
  static const int BLOCK_SIZE_KB = 1; // Block size in KB
  static const int BYTES_PER_BLOCK = BLOCK_SIZE_KB * 90;

  string name;
  int matrixSize; // Size of the square matrix (n x n)
  int blockSize;  // Number of rows/columns in each block
  int noOfBlocksInRow;

  // Constructor
  Matrix(const string &matrixName);

  // Methods
  vector<int> readRow(ifstream &file);
  void saveBlock(const vector<vector<int>> &block, const string &filename);
  int calculateBlockSize();
  void calculateBlocksInRow();
  bool loadAndPartition(const string &inputFilePath);
  vector<vector<int>> getBlock(int blockRow, int blockCol);
};

#endif // MATRIX_H
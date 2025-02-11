#ifndef MATRIX_CATALOGUE_H
#define MATRIX_CATALOGUE_H

#include "global.h"
#include "matrix.h"
// #include <unordered_map>

class MatrixCatalogue
{
private:
  unordered_map<string, Matrix *> matrices;

public:
  // Constructor and Destructor
  MatrixCatalogue() {}
  ~MatrixCatalogue();

  // Matrix management functions
  void insertMatrix(Matrix *matrix);
  void deleteMatrix(string matrixName);
  Matrix *getMatrix(string matrixName);
  bool isMatrix(string matrixName);

  // Utility functions
  void print();
};

#endif // MATRIX_CATALOGUE_H

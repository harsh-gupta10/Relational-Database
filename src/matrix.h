#ifndef MATRIX_H
#define MATRIX_H

#include "global.h"

class Matrix {
public:
    string name;
    vector<vector<int>> data; // Change to int for integer-only matrix
    int rowCount;
    int columnCount = 0;

    // Pagination variables
    vector<vector<int>> currentPage; // Change to int for integer-only matrix
    vector<vector<vector<int>>> pages; // Change to int for integer-only matrix
    const int MAX_ROWS_PER_PAGE = 50; // Define max rows per page

    Matrix(const string& matrixName);
    bool load(const string& filePath);
    
    // New methods for pagination
    void addRowToPage(const vector<int>& row); // Change to int for integer-only matrix
    vector<vector<int>> getPage(int pageIndex); // Change to int for integer-only matrix
    bool print();
    bool rotate();
    bool exportMatrix();
    bool checkAntiSymmetric();


    int getTotalPages();
};

#endif // MATRIX_H

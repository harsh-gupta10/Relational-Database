#ifndef MATRIX_H
#define MATRIX_H

#include "global.h"

class Matrix {
public:
    string name;
    vector<vector<double>> data; // Assuming matrix data is of type double
    int rowCount;
    int columnCount;

    // Pagination variables
    vector<vector<double>> currentPage;
    vector<vector<vector<double>>> pages; // Each page contains rows
    const int MAX_ROWS_PER_PAGE = 100; // Define max rows per page

    Matrix(const string& matrixName);
    bool load(const string& filePath);
    
    // New methods for pagination
    void addRowToPage(const vector<double>& row);
    vector<vector<double>> getPage(int pageIndex);
    int getTotalPages();
};

#endif // MATRIX_H

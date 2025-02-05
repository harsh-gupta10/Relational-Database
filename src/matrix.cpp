#include "matrix.h"
#include <fstream>
#include <sstream>

Matrix::Matrix(const string& matrixName) : name(matrixName), rowCount(0), columnCount(0) {}

bool Matrix::load(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    string line;
    while (getline(file, line)) {
        vector<double> row;
        stringstream ss(line);
        double value;
        while (ss >> value) {
            row.push_back(value);
            if (ss.peek() == ',') ss.ignore();
        }
        addRowToPage(row); // Use the new method to add rows to pages
        rowCount++;
    }
    columnCount = data.empty() ? 0 : data[0].size();
    return true;
}

// New methods for pagination
void Matrix::addRowToPage(const vector<double>& row) {
    if (currentPage.size() < MAX_ROWS_PER_PAGE) {
        currentPage.push_back(row);
    } else {
        pages.push_back(currentPage);
        currentPage.clear();
        currentPage.push_back(row);
    }
}

vector<vector<double>> Matrix::getPage(int pageIndex) {
    if (pageIndex < pages.size()) {
        return pages[pageIndex];
    }
    return {};
}

int Matrix::getTotalPages() {
    return pages.size() + (currentPage.empty() ? 0 : 1);
}

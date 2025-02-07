#include "matrix.h"
#include <fstream>
#include <sstream>
#include <iostream> // Include for debugging output

Matrix::Matrix(const string& matrixName) : name(matrixName), rowCount(0), columnCount(0) {}

bool Matrix::load(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    string line;
    int pageIndex = 0; // Initialize page index
    while (getline(file, line)) {
        vector<int> row; // Change to int for integer-only matrix
        stringstream ss(line);
        int value; // Change to int for integer-only matrix
        while (ss >> value) {
            row.push_back(value);
            if (ss.peek() == ',') ss.ignore();
        }
        
        addRowToPage(row); // Use the new method to add rows to pages
        rowCount++;
        
        // Set columnCount based on the first row
        if (rowCount == 1) {
            columnCount = row.size();
        }

        // If the current page is filled, save it to disk
        if (currentPage.size() == MAX_ROWS_PER_PAGE) {
            string tempFilePath = "../data/temp/" + name + "_page_" + to_string(pageIndex) + ".txt"; // Change to .txt for human-readable format
            ofstream tempFile(tempFilePath);
            for (const auto& pageRow : currentPage) {
                for (size_t j = 0; j < pageRow.size(); ++j) {
                    tempFile << pageRow[j];
                    if (j < pageRow.size() - 1) {
                        tempFile << " "; // Space-separated values
                    }
                }
                tempFile << std::endl; // New line for each row
            }
            tempFile.close();
            currentPage.clear(); // Clear the current page after saving
            pageIndex++; // Increment page index
        }
    }

    // Save any remaining rows in the current page
    if (!currentPage.empty()) {
        string tempFilePath = "../data/temp/" + name + "_page_" + to_string(pageIndex) + ".txt"; // Change to .txt for human-readable format
        ofstream tempFile(tempFilePath);
        for (const auto& pageRow : currentPage) {
            for (size_t j = 0; j < pageRow.size(); ++j) {
                tempFile << pageRow[j];
                if (j < pageRow.size() - 1) {
                    tempFile << " "; // Space-separated values
                }
            }
            tempFile << std::endl; // New line for each row
        }
        tempFile.close();
    }

    return true;
}

// New methods for pagination
void Matrix::addRowToPage(const vector<int>& row) { // Change to int for integer-only matrix
    if (currentPage.size() < MAX_ROWS_PER_PAGE) {
        currentPage.push_back(row);
    }
}

vector<vector<int>> Matrix::getPage(int pageIndex) { // Change to int for integer-only matrix
    if (pageIndex < pages.size()) {
        return pages[pageIndex];
    }
    return {};
}

bool Matrix::print() {
    for (size_t i = 0; i < pages.size(); ++i) {
        cout << "Page " << i + 1 << ":" << endl;
        for (const auto& pageRow : pages[i]) {
            for (size_t j = 0; j < pageRow.size(); ++j) {
                cout << pageRow[j];
                if (j < pageRow.size() - 1) {
                    cout << ", "; // Comma-separated values
                }
            }
            cout << endl; // New line for each row
        }
    }

    if (!currentPage.empty()) {
        cout << "Page " << pages.size() + 1 << ":" << endl;
        for (const auto& pageRow : currentPage) {
            for (size_t j = 0; j < pageRow.size(); ++j) {
                cout << pageRow[j];
                if (j < pageRow.size() - 1) {
                    cout << ", "; // Comma-separated values
                }
            }
            cout << endl; // New line for each row
        }
    }

    return true;
}


int Matrix::getTotalPages() {
    return pages.size() + (currentPage.empty() ? 0 : 1);
}

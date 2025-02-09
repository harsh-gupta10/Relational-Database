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
    int totalPages = getTotalPages(); // Get the number of pages (from disk)

    for (int pageIndex = 0; pageIndex < totalPages; pageIndex++) {
        string tempFilePath = "../data/temp/" + name + "_page_" + to_string(pageIndex) + ".txt";
        ifstream tempFile(tempFilePath);
        if (!tempFile.is_open()) {
            cerr << "Error: Could not open " << tempFilePath << endl;
            return false;
        }

        cout << "Page " << pageIndex + 1 << ":" << endl;

        string line;
        while (getline(tempFile, line)) {
            cout << line << endl;  // Print each line as stored in the temp file
        }

        tempFile.close();
    }

    return true;
}

bool Matrix::rotate() {
    cout<<"Rotating matrix"<<endl;
    if (rowCount == 0 || columnCount == 0) {
        return false; // No data to rotate
    }

    vector<vector<int>> fullMatrix;

    // Step 1: Load the matrix from temp files
    int totalPages = getTotalPages(); // Get the number of pages (from disk)
    for (int pageIndex = 0; pageIndex < totalPages; pageIndex++) {
        string tempFilePath = "../data/temp/" + name + "_page_" + to_string(pageIndex) + ".txt";
        ifstream tempFile(tempFilePath);
        if (!tempFile.is_open()) {
            cerr << "Error: Could not open " << tempFilePath << endl;
            return false;
        }

        string line;
        while (getline(tempFile, line)) {
            vector<int> row;
            stringstream ss(line);
            int value;
            while (ss >> value) {
                row.push_back(value);
                if (ss.peek() == ' ') ss.ignore(); // Ignore space separator
            }
            fullMatrix.push_back(row);
        }
        tempFile.close();
    }

    // Step 2: Perform 90-degree rotation
    vector<vector<int>> rotatedMatrix(columnCount, vector<int>(rowCount));
    for (int i = 0; i < rowCount; ++i) {
        for (int j = 0; j < columnCount; ++j) {
            rotatedMatrix[j][rowCount - 1 - i] = fullMatrix[i][j];
        }
    }

    // Step 3: Update row and column count
    swap(rowCount, columnCount); // Swap dimensions after rotation

    // Step 4: Clear temp storage and save rotated matrix back to temp files
    pages.clear();
    currentPage.clear();

    int pageIndex = 0;
    vector<vector<int>> newPage;
    for (const auto& row : rotatedMatrix) {
        newPage.push_back(row);
        if (newPage.size() == MAX_ROWS_PER_PAGE) {
            // Save this page to a temp file
            string tempFilePath = "../data/temp/" + name + "_page_" + to_string(pageIndex) + ".txt";
            ofstream tempFile(tempFilePath);
            for (const auto& pageRow : newPage) {
                for (size_t j = 0; j < pageRow.size(); ++j) {
                    tempFile << pageRow[j];
                    if (j < pageRow.size() - 1) tempFile << " ";
                }
                tempFile << endl;
            }
            tempFile.close();
            newPage.clear();
            pageIndex++;
        }
    }

    // Save any remaining rows in the last temp file
    if (!newPage.empty()) {
        string tempFilePath = "../data/temp/" + name + "_page_" + to_string(pageIndex) + ".txt";
        ofstream tempFile(tempFilePath);
        for (const auto& pageRow : newPage) {
            for (size_t j = 0; j < pageRow.size(); ++j) {
                tempFile << pageRow[j];
                if (j < pageRow.size() - 1) tempFile << " ";
            }
            tempFile << endl;
        }
        tempFile.close();
    }

    return true;
}

bool Matrix::exportMatrix() {
    cout<<"Exporting matrix"<<endl;
    int totalPages = getTotalPages(); // Get the number of pages (from disk)

    ofstream file("../data/" + name + ".csv");
    if (!file.is_open()) {
        cerr << "Error: Could not open " << name << ".csv" << endl;
        return false;
    }

    for (int pageIndex = 0; pageIndex < totalPages; pageIndex++) {
        string tempFilePath = "../data/temp/" + name + "_page_" + to_string(pageIndex) + ".txt";
        ifstream tempFile(tempFilePath);
        if (!tempFile.is_open()) {
            cerr << "Error: Could not open " << tempFilePath << endl;
            return false;
        }
        string line;
        while (getline(tempFile, line)) {
            file << line << endl;  // Write each line to the output file
        }

        tempFile.close();
    }

    file.close();
    return true;
}

int Matrix::getTotalPages() {
    return pages.size() + (currentPage.empty() ? 0 : 1);
}

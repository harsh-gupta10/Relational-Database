#include <iostream>
#include <fstream>

using namespace std;

int main() {
    ofstream file("matrix_50x50.csv"); // Save to a file

    if (!file) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    int n = 17; // Size of the matrix
    for (int i = 1; i <= n * n; i++) {
        file << i; // Print number

        // Add a comma if it's not the last element in the row
        if (i % n != 0)
            file << ",";
        else
            file << "\n"; // New line at the end of each row
    }

    file.close();
    cout << "Matrix generated and saved to matrix_50x50.csv" << endl;

    return 0;
}

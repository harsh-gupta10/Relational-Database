#include "matrix.h"
#include <fstream>
#include <sstream>
#include <cmath>

Matrix::Matrix(const string &matrixName)
    : name(matrixName), matrixSize(0), blockSize(0), noOfBlocksInRow(0) {}

int Matrix::calculateBlockSize()
{
  int sizeof_int = sizeof(int);
  int NoOfInts = BYTES_PER_BLOCK / sizeof_int;
  return static_cast<int>(floor(sqrt(NoOfInts)));
}

void Matrix::calculateBlocksInRow()
{
  noOfBlocksInRow = static_cast<int>(ceil(static_cast<double>(matrixSize) / blockSize));
}

vector<int> Matrix::readRow(ifstream &file)
{
  string line;
  if (getline(file, line))
  {
    stringstream ss(line);
    vector<int> row;
    string cell;
    while (getline(ss, cell, ','))
    {
      row.push_back(stoi(cell));
    }
    return row;
  }
  return {};
}

void Matrix::saveBlock(const vector<vector<int>> &block, const string &filename)
{
  ofstream file("../data/temp/" + filename);
  for (const auto &row : block)
  {
    for (size_t j = 0; j < row.size(); j++)
    {
      file << row[j] << (j == row.size() - 1 ? "" : ",");
    }
    file << "\n";
  }
  file.close();
}

bool Matrix::loadAndPartition(const string &inputFilePath)
{
  ifstream file(inputFilePath);
  if (!file.is_open())
  {
    cerr << "Error opening file: " << inputFilePath << endl;
    return false;
  }

  // Calculate block size based on memory constraints
  blockSize = calculateBlockSize();

  // First pass: read the matrix and get dimensions
  vector<vector<int>> matrix;
  while (!file.eof())
  {
    vector<int> row = readRow(file);
    if (row.empty())
      break;
    matrix.push_back(row);
  }
  file.close();

  // Set matrix size (assuming square matrix)
  matrixSize = matrix.size();

  // Calculate number of blocks needed
  calculateBlocksInRow();

  // Partition into blocks and save
  for (int i = 0; i < noOfBlocksInRow; i++)
  {
    for (int j = 0; j < noOfBlocksInRow; j++)
    {
      vector<vector<int>> block;

      // Create block
      for (int bi = 0; bi < blockSize; bi++)
      {
        int globalRow = i * blockSize + bi;
        if (globalRow < matrixSize)
        {
          vector<int> blockRow;
          for (int bj = 0; bj < blockSize; bj++)
          {
            int globalCol = j * blockSize + bj;
            if (globalCol < matrixSize)
            {
              blockRow.push_back(matrix[globalRow][globalCol]);
            }
            else
            {
              blockRow.push_back(-1); // Padding
            }
          }
          block.push_back(blockRow);
        }
        else
        {
          block.push_back(vector<int>(blockSize, -1)); // Padding
        }
      }

      // Save block to file
      string filename = name + "_" + to_string(i) + "_" + to_string(j) + ".csv";
      saveBlock(block, filename);
    }
  }

  return true;
}

vector<vector<int>> Matrix::getBlock(int blockRow, int blockCol)
{
  string filename = name + "_" + to_string(blockRow) + "_" + to_string(blockCol) + ".csv";
  vector<vector<int>> block;

  ifstream file("../data/temp/" + filename);
  if (!file.is_open())
  {
    return block; // Return empty block if file cannot be opened
  }

  while (!file.eof())
  {
    vector<int> row = readRow(file);
    if (row.empty())
      break;
    block.push_back(row);
  }
  file.close();

  return block;
}
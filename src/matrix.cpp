#include "matrix.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <limits>

static const int BLOCK_SIZE_KB = 1; // Block size in KB
static const int BYTES_PER_BLOCK = BLOCK_SIZE_KB * 90;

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

// Helper function to skip to the start of a specific row and column
void skipToPosition(ifstream &file, int row, int col)
{
  file.clear();
  file.seekg(0);

  // Skip to the correct row
  string unused;
  for (int i = 0; i < row; i++)
    getline(file, unused);

  // Skip to the correct column
  if (col > 0)
  {
    for (int i = 0; i < col; i++)
    {
      char ch;
      while (file.get(ch) && ch != ',')
      {
      }
    }
  }
}

// Read a single value from the current position
int readSingleValue(ifstream &file)
{
  string value;
  char ch;

  while (file.get(ch))
  {
    if (ch == ',' || ch == '\n')
      break;
    value += ch;
  }

  return value.empty() ? numeric_limits<int>::max() : stoi(value);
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

  // Count rows to determine matrix size
  matrixSize = 0;
  string line;
  while (getline(file, line))
    matrixSize++;

  // Calculate number of blocks needed
  calculateBlocksInRow();

  // Process one block at a time
  for (int blockRow = 0; blockRow < noOfBlocksInRow; blockRow++)
  {
    for (int blockCol = 0; blockCol < noOfBlocksInRow; blockCol++)
    {
      // Initialize empty block with padding
      vector<vector<int>> block(blockSize, vector<int>(blockSize, numeric_limits<int>::max()));

      // Calculate starting positions for this block
      int startRow = blockRow * blockSize;
      int startCol = blockCol * blockSize;

      // Read values for this block
      for (int localRow = 0; localRow < blockSize; localRow++)
      {
        int globalRow = startRow + localRow;
        if (globalRow >= matrixSize)
          break;

        // Position file pointer at the start of the needed values
        skipToPosition(file, globalRow, startCol);

        // Read values for this block row
        for (int localCol = 0; localCol < blockSize; localCol++)
        {
          int globalCol = startCol + localCol;
          if (globalCol >= matrixSize)
            break;

          block[localRow][localCol] = readSingleValue(file);
        }
      }

      // Save the block
      string filename = name + "_" + to_string(blockRow) + "_" + to_string(blockCol) + ".csv";
      cout << "Saving block to file: " << filename << endl;
      saveBlock(block, filename);
    }
  }

  file.close();
  return true;
}

void Matrix::saveBlock(const vector<vector<int>> &block, const string &filename)
{
  ofstream file("../data/temp2/" + filename);
  for (const auto &row : block)
  {
    for (size_t j = 0; j < row.size(); j++)
    {
      if (row[j] == numeric_limits<int>::max())
        file << "null";
      else
        file << row[j];
      file << (j == row.size() - 1 ? "" : ",");
    }
    file << "\n";
  }
  file.close();
}

vector<vector<int>> Matrix::getBlock(int blockRow, int blockCol)
{
  string filename = name + "_" + to_string(blockRow) + "_" + to_string(blockCol) + ".csv";
  vector<vector<int>> block;

  ifstream file("../data/temp/" + filename);
  if (!file.is_open())
  {
    return block;
  }

  string line;
  while (getline(file, line))
  {
    stringstream ss(line);
    vector<int> row;
    string cell;
    while (getline(ss, cell, ','))
    {
      if (cell == "null")
        row.push_back(numeric_limits<int>::max());
      else
        row.push_back(stoi(cell));
    }
    block.push_back(row);
  }
  file.close();

  return block;
}




bool Matrix::print()
{
  return true;
}

bool Matrix::rotate()
{
  return true;
}

bool Matrix::exportMatrix()
{
  return true;
}
bool Matrix::checkAntiSymmetric()
{
  return true;
}

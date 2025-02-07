#include "matrix.h"
#include <fstream>

/**
 * @brief
 * SYNTAX: CHECKANTISYM matrix_name
 */

bool syntacticParseCheckAntiSymmetric()
{
    logger.log("syntacticParseCheckAntiSymmetric");
    
    if (tokenizedQuery.size() != 3)
    {
        cout << "SYNTAX ERROR: Invalid number of arguments." << endl;
        return false;
    }
    
    parsedQuery.queryType = CHECKANTISYM;
    parsedQuery.checkAntiSymmetricMatrixName1 = tokenizedQuery[1];
    parsedQuery.checkAntiSymmetricMatrixName2 = tokenizedQuery[2];
    return true;
}

bool semanticParseCheckAntiSymmetric()
{
    logger.log("semanticParseCheckAntiSymmetric");
    
    string filePath1 = "../data/" + parsedQuery.checkAntiSymmetricMatrixName1;
    string filePath2 = "../data/" + parsedQuery.checkAntiSymmetricMatrixName2;
    // cout<<filePath1<<endl;
    // cout<<filePath2<<endl;
    
    if (isFileExists(filePath1) && isFileExists(filePath2))
    {
        return true;
    }
    
    cout << "SEMANTIC ERROR: One or both matrix files do not exist." << endl;
    return false;
}
vector<vector<int>> loadMatrixData(const string &matrixName)
{
    vector<vector<int>> matrixData;
    int pageIndex = 0;
    while (true)
    {
        string tempFilePath = "../data/temp/" + matrixName + "_page_" + to_string(pageIndex) + ".txt";
        ifstream tempFile(tempFilePath);
        if (!tempFile.is_open())
        {
            break;
        }
        string line;
        while (getline(tempFile, line))
        {
            vector<int> row;
            stringstream ss(line);
            int value;
            while (ss >> value)
            {
                row.push_back(value);
                if (ss.peek() == ' ') ss.ignore();
            }
            matrixData.push_back(row);
        }
        tempFile.close();
        pageIndex++;
    }
    return matrixData;
}

void executeCheckAntiSymmetric()
{
    logger.log("executeCheckAntiSymmetric");
    
    vector<vector<int>> matrixData1 = loadMatrixData(parsedQuery.checkAntiSymmetricMatrixName1);
    vector<vector<int>> matrixData2 = loadMatrixData(parsedQuery.checkAntiSymmetricMatrixName2);
    
    int rowCount1 = matrixData1.size();
    int columnCount1 = (rowCount1 > 0) ? matrixData1[0].size() : 0;
    int rowCount2 = matrixData2.size();
    int columnCount2 = (rowCount2 > 0) ? matrixData2[0].size() : 0;
    
    if (rowCount1 != rowCount2 || columnCount1 != columnCount2)
    {
        cout << "ERROR: Matrices must have the same dimensions for antisymmetry check." << endl;
        return;
    }
    
    bool isAntiSymmetric = true;
    for (int i = 0; i < rowCount1; ++i)
    {
        for (int j = 0; j < columnCount1; ++j)
        {
            if (matrixData1[i][j] != -matrixData2[j][i])
            {
                isAntiSymmetric = false;
                break;
            }
        }
        if (!isAntiSymmetric) break;
    }
    
    cout << (isAntiSymmetric ? "True" : "False") << endl;
}

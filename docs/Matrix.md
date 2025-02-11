# Matrix Block Partitioning System Documentation

## Table of Contents
1. Overview
2. System Architecture
3. Implementation Details
4. Memory Management
5. File Structure
6. Algorithms
7. Design Decisions & Problem Solutions
8. Usage Examples
9. Best Practices
10. Performance Considerations

## 1. Overview

The Matrix Block Partitioning System is designed to handle large matrices efficiently by partitioning them into smaller blocks that can be processed within memory constraints. This system is particularly useful for operations on matrices that are too large to fit entirely in memory.

### Key Features
- Memory-efficient matrix handling
- Block-wise processing
- Automatic block size calculation
- Systematic storage management
- Catalogue-based matrix management

### Core Requirements
- Process matrices larger than available memory
- Maximum block size of 1KB
- Maintain data integrity
- Efficient access to matrix blocks

## 2. System Architecture

### 2.1 Core Components

#### Matrix Class
Handles individual matrices and their block operations:
- Partitioning logic
- Block management
- File I/O operations
- Memory management

#### MatrixCatalogue Class
Manages multiple matrices in the system:
- Matrix registration
- Resource management
- Block file cleanup
- Matrix lookup services

### 2.2 Component Interaction
```
[Input Matrix File] → [Matrix Class] → [Block Files]
                        ↕
                 [MatrixCatalogue]
```

## 3. Implementation Details

### 3.1 Matrix Class Structure
```cpp
class Matrix {
    private:
        static const int BLOCK_SIZE_KB = 1;
        static const int BYTES_PER_BLOCK = BLOCK_SIZE_KB * 1024;
        
    public:
        string name;
        int matrixSize;
        int blockSize;
        int noOfBlocksInRow;
}
```

### 3.2 Block Management
Each block is stored in a separate CSV file with naming convention:
```
[matrix_name]_[row_index]_[column_index].csv
```

### 3.3 Memory Constraints
- Block size calculated based on BLOCK_SIZE_KB
- Each block limited to 1KB of memory
- Dynamic padding for incomplete blocks

## 4. Memory Management

### 4.1 Block Size Calculation
```cpp
int calculateBlockSize() {
    int sizeof_int = sizeof(int);
    int NoOfInts = BYTES_PER_BLOCK / sizeof_int;
    return static_cast<int>(floor(sqrt(NoOfInts)));
}
```

### 4.2 Memory Optimization Techniques
1. Stream-based file reading
2. Single block processing
3. Minimal memory footprint
4. Efficient padding handling

## 5. File Structure

### 5.1 Directory Layout
```
/data
  /temp
    - matrix1_0_0.csv
    - matrix1_0_1.csv
    - ...
```

### 5.2 Block File Format
- CSV format for easy debugging
- Null padding for incomplete blocks
- Consistent block sizes

## 6. Algorithms

### 6.1 Matrix Partitioning Algorithm
1. Calculate optimal block size
2. Determine number of blocks needed
3. For each block position:
   - Read required values
   - Apply padding if needed
   - Save to separate file

### 6.2 Block Access Algorithm
1. Calculate block coordinates
2. Load specific block file
3. Parse block data
4. Return block matrix

## 7. Design Decisions & Problem Solutions

### 7.1 Initial Challenges

#### Challenge 1: Full Row Reading
**Problem**: Initially reading entire rows exceeded memory constraints
**Solution**: Implemented targeted block reading that only reads required elements

#### Challenge 2: Padding Values
**Problem**: Using -1 as padding could conflict with valid data
**Solution**: Switched to using MAX_INT and "null" in CSV files

#### Challenge 3: Block Alignment
**Problem**: Incorrect block boundaries led to misaligned data
**Solution**: Implemented precise file positioning and block calculation

### 7.2 Design Choices

1. **CSV Format Choice**
   - Pros: Human-readable, easy debugging
   - Cons: Space inefficient
   - Decision: Maintainability over storage efficiency

2. **Block Size Calculation**
   - Dynamic calculation based on integer size
   - Square blocks for simplicity
   - Automatic padding handling

3. **Catalogue Implementation**
   - Centralized management
   - Resource cleanup
   - Consistent interface with Table system

## 8. Usage Examples

### 8.1 Basic Usage
```cpp
// Create and load matrix
Matrix* matrix = new Matrix("example");
matrix->loadAndPartition("input.csv");

// Register with catalogue
matrixCatalogue.insertMatrix(matrix);

// Access blocks
vector<vector<int>> block = matrix->getBlock(0, 1);
```

### 8.2 Common Operations
```cpp
// Check if matrix exists
if (matrixCatalogue.isMatrix("example")) {
    // Get matrix reference
    Matrix* matrix = matrixCatalogue.getMatrix("example");
    
    // Process blocks
    for (int i = 0; i < matrix->noOfBlocksInRow; i++) {
        for (int j = 0; j < matrix->noOfBlocksInRow; j++) {
            auto block = matrix->getBlock(i, j);
            // Process block...
        }
    }
}
```

## 9. Best Practices

1. **Resource Management**
   - Always delete matrices through the catalogue
   - Use catalogue for matrix operations
   - Check matrix existence before operations

2. **Error Handling**
   - Validate input files
   - Check block boundaries
   - Handle file I/O errors

3. **Memory Usage**
   - Process one block at a time
   - Release resources promptly
   - Monitor temporary file usage

## 10. Performance Considerations

### 10.1 Optimization Opportunities
1. Binary file format for blocks
2. Caching frequently used blocks
3. Parallel block processing
4. Compression for stored blocks

### 10.2 Current Limitations
1. CSV overhead
2. Sequential block access
3. File I/O bottlenecks

### 10.3 Future Improvements
1. Implement block caching
2. Add binary storage option
3. Support for sparse matrices
4. Parallel processing capabilities

## Conclusion

The Matrix Block Partitioning System provides a robust solution for handling large matrices within memory constraints. Through careful design and implementation choices, it successfully addresses the challenges of memory management, data integrity, and system performance. The system's modular architecture and clear interfaces make it maintainable and extensible for future enhancements.

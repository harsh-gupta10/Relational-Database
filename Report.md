# Data Systems Phase-1 Report

## Assumptions

1. **Matrix Size**: The matrices provided are square \(n \times n\) with \(n \leq 10^4\).
2. **Storage Format**: The input matrices are stored as CSV files, where each row represents a matrix row, and values are comma-separated.
3. **Block Size**:
   - The block size is computed dynamically to fit within a predefined memory limit of 1KB per block.
4. **Storage Path**:
   - The loaded matrix is stored as blocks in `/data/temp2/`.
   - Exported matrices are saved in `/data/`.
5. **Handling of Null Values**:
   - If a matrix entry is missing or exceeds bounds, it is stored as `null` in the block files.
   - The value `limits::max()` is used to represent `null` in memory.
6. **File Handling**:
   - File I/O operations ensure that the cursor is properly reset before reading specific rows and columns.
   - If a block file is missing, it is assumed to contain all `null` values.
7. **Operations In-Place Constraints**:
   - Uses up to 2 extra temporary blocks for in-place operations.

## Implementation Details

### SOURCE
- Reads the source file with extension `.ra`.
- Resets `tokenizedQuery` and `parsedQuery`.
- Tokenizes each query from the source file and executes `doCommand()` on it.

### LOAD MATRIX
- Opens the CSV file from `/data/`.
- Determines the number of rows to calculate the matrix size.
- Computes the block size using `calculateBlockSize()`, which determines how many integers fit within the 1KB block limit.
- Iterates through the matrix row by row, using `skipToPosition()` to navigate the file efficiently.
- Reads values and stores them in blocks of size `blockSize × blockSize`.
- Saves each block to `/data/temp2/`.

### PRINT MATRIX
- Reads required blocks from storage using `getBlock()`.
- Iterates through the blocks row by row and column by column.
- Prints up to 20 rows and 20 columns while handling `null` values appropriately.
- Uses efficient block-loading techniques to minimize memory usage.

### EXPORT MATRIX
- Iterates through stored blocks using `getBlock()`.
- Constructs the full matrix row by row by merging blocks.
- Writes the reconstructed matrix to a CSV file in `/data/`.
- Ensures correct formatting and handles missing values.

### CROSS TRANSPOSE
- Iterates through blocks of two matrices using `getBlock()`.
- Transposes each block in memory using `transposeBlock()`.
- Swaps corresponding transposed blocks in place.
- Ensures only a single block from both matrices is loaded into memory once to optimize efficiency.

### CHECK ANTI-SYMMETRY
- Ensures matrix dimensions match between `A` and `B`.
- Iterates through blocks in a nested loop.
- Compares `A[i][j]` with `-B[j][i]`, handling missing values properly.
- If any mismatch is found, prints the position and returns `false`.
- If all comparisons pass, returns `true`.

### Error Handling
- Ensures proper file opening and closing.
- Handles cases where blocks are missing by treating them as `null`.
- Detects invalid input and missing files to prevent crashes.
- Logs errors for debugging and diagnostics.

## Contribution
- **Harsh Gupta**: LOAD MATRIX and SOURCE commands  
- **Aditya Garg**: CHECK ANTI-SYMMETRIC , ROTATE and PRINT MATRIX commands  
- **Ishan Gupta**: CROSS TRANSPOSE and EXPORT MATRIX commands


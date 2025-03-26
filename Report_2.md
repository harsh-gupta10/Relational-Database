# Data Systems Implementation README

1. **Data Format**: The input data is assumed to be in a compatible format for processing by the executors.
2. **Memory Management**: The operations are designed to optimize memory usage, ensuring efficient handling of large datasets.
3. **Error Handling**: The implementation includes error handling for invalid inputs and file operations.

## Implementation Details

### EXTERNAL SORT

- Implements an external sorting algorithm to handle large datasets that do not fit into memory.
- Utilizes efficient I/O operations to read and write data in blocks.

### SORT

+- Implements a sorting mechanism that parses and validates sorting queries.
+- The `syntacticParseSORT` function checks the syntax of the SORT command, ensuring the correct format and matching columns with sorting directions.
+- The `semanticParseSORT` function verifies the existence of the specified table and columns before executing the sort operation.
+- The `executeSORT` function retrieves the specified table and utilizes the `ExternalSort` class to perform the sorting operation on the data.
+- The `ExternalSort` class handles the external sorting process, including generating temporary files, sorting data in runs, and merging sorted runs efficiently.
+- The sorting is performed in a way that optimizes memory usage, allowing for large datasets that exceed available memory.

### ORDER BY
- Implements functionality to order data based on specified criteria.
- The `syntacticParseORDERBY` function checks the syntax of the ORDER BY command, ensuring the correct format and extracting the result table name, sort column, and sorting direction.
- The `semanticParseORDERBY` function verifies the existence of the specified source table and checks that the result table name is not already in use.
- The `executeORDERBY` function retrieves the specified source table and utilizes the `ExternalSort` class to perform the ordering operation on the data.
- The `ExternalSort::performOrderBy` method creates a new table with the same structure as the original table and sorts the data based on the specified column and direction, writing the results to the new table.

### JOIN

- Implements join operations to combine datasets based on common keys.
- Supports various join types (inner, outer, etc.) and optimizes performance for large datasets.

### GROUP BY

- Implements grouping operations to aggregate data based on specified keys.
- Supports various aggregation functions and optimizes memory usage during processing.

## Contribution

- **Harsh Gupta**: OrderBy working, resolved merge conflicts, and sorting implementation.
- **Aditya Garg**: GroupBy corrections and completed GroupBy functionality.
- **Ishan Gupta**: Completed partition hash join and related functionalities.

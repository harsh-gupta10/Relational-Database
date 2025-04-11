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

### Group By

- Implements grouping and aggregation operations on large datasets
- Processes data in batches of 10 blocks to ensure efficient memory usage
- Utilizes external memory processing to handle memory constraints
- Uses hash-based partitioning for data distribution
- Stores intermediate results in temporary files

- Supports multiple aggregation functions:
    - Sum
    - Count
    - Average
    - Maximum
    - Minimum

- Provides advanced filtering through HAVING clause
    - Applies aggregate function first
    - Compares result against specified conditions
    - Filters groups based on defined criteria

- Performs comprehensive result processing:
    - Sorts results by group key
    - Writes processed data to resultant table
    - Automatically cleans up temporary files after processing

- Designed for scalable and memory-efficient data aggregation
- Supports complex querying across large datasets
- Ensures optimal performance through strategic data handling

### JOIN
- The syntax for the `JOIN` operation is:
  ```
  R <- JOIN relation_name1, relation_name2 ON column_name1 , column_name2
  ```
- `syntacticParseJOIN()` ensures correct command format by verifying:
  - The presence of exactly 8 tokens.
  - The presence of the `ON` keyword at the correct position.
  - Extraction of result relation name, source relation names, and join column names.

- `semanticParseJOIN()` validates the join operation by checking:
  - The resultant relation does not already exist.
  - Both source tables exist in the catalogue.
  - The specified columns exist in their respective tables.

- The `executeJOIN()` function follows a **partitioned hash join** approach:
  1. **Partitioning Phase:**
     - The data from both relations is split into partitions using a hash function applied to the join keys.
     - Data is written to temporary files when a partition buffer reaches its capacity.
  2. **Joining Phase:**
     - For each partition, corresponding blocks from both tables are loaded.
     - A hash table is built for the first table's partition.
     - The second table's partition is scanned, and matches are joined with the hash table entries.
  3. **Result Storage:**
     - The final joined rows are written to the resultant table.
     - Temporary files are removed after processing.
     - The resultant table is blockified and inserted into the catalogue.
  4. **Sorting the Result:**
     - External sorting is performed on the resultant table using `ExternalSort`.


<<<<<<< Updated upstream

=======
- Implements grouping operations to aggregate data based on specified keys.
- Supports various aggregation functions and optimizes memory usage during processing.
  
>>>>>>> Stashed changes
## Contribution

- **Harsh Gupta**: OrderBy working, resolved merge conflicts, and sorting implementation.
- **Aditya Garg**: Completed GroupBy functionality and related functionalities.
- **Ishan Gupta**: Completed partition hash join and related functionalities.

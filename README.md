# Relational-Database

> _A minimalist, integer-only, read-optimized Relational Database Management System built from scratch in C++_

## 📋 Table of Contents
- [Overview](#overview)
- [Features](#features)
- [System Architecture](#system-architecture)
- [Installation & Setup](#installation--setup)
- [Data Format](#data-format)
- [Command Reference](#command-reference)
  - [Table Operations](#table-operations)
  - [Matrix Operations](#matrix-operations)
  - [Relational Algebra](#relational-algebra)
  - [Advanced Queries](#advanced-queries)
  - [Indexing Operations](#indexing-operations)
- [Project Phases](#project-phases)
- [Usage Examples](#usage-examples)
- [Technical Specifications](#technical-specifications)
- [Contributing](#contributing)

---

## 🎯 Overview

Relational-Database is an educational relational database management system designed for the Data Systems course. Built entirely in C++, it demonstrates fundamental database concepts including relational algebra, external sorting, indexing, and query optimization.

### Key Characteristics
- **Integer-only data types** - Simplified type system for educational clarity
- **Read-optimized design** - Focus on query processing and retrieval
- **Block-based storage** - Simulates real-world disk I/O patterns
- **Buffer management** - FIFO-based buffer pool with configurable size
- **Single-threaded execution** - Simplified concurrency model

---

## ✨ Features

### Core Functionality
- ✅ Relational algebra operators (SELECT, PROJECT, JOIN, CROSS)
- ✅ External sorting with K-way merge sort
- ✅ Hash-based join operations
- ✅ Indexing structures for optimized queries
- ✅ Matrix operations (load, transpose, rotation)
- ✅ GROUP BY with aggregates (MAX, MIN, COUNT, SUM, AVG)
- ✅ ORDER BY with multi-column sorting
- ✅ Data manipulation (INSERT, UPDATE, DELETE)
- ✅ Batch query execution via SOURCE command

### Supported Operations
| Category | Operations |
|----------|------------|
| **Data Definition** | LOAD, CLEAR, LIST TABLES |
| **Data Manipulation** | INSERT, UPDATE, DELETE |
| **Query Operations** | SELECT, PROJECT, JOIN, SEARCH |
| **Aggregation** | GROUP BY, ORDER BY, SORT |
| **Matrix Operations** | LOAD MATRIX, ROTATE, CROSSTRANSPOSE, CHECKANTISYM |
| **System Commands** | EXPORT, RENAME, SOURCE, QUIT |

---

## 🏗️ System Architecture

```
┌─────────────────────────────────────────────────────┐
│                   Query Interface                    │
└───────────────────┬─────────────────────────────────┘
                    │
        ┌───────────▼──────────┐
        │  Syntactic Parser    │
        └───────────┬──────────┘
                    │
        ┌───────────▼──────────┐
        │  Semantic Parser     │
        └───────────┬──────────┘
                    │
        ┌───────────▼──────────┐
        │   Query Executor     │
        └───────────┬──────────┘
                    │
        ┌───────────▼──────────┐
        │   Buffer Manager     │ ◄─── FIFO Queue (10 blocks)
        └───────────┬──────────┘
                    │
        ┌───────────▼──────────┐
        │   Table Catalogue    │
        └───────────┬──────────┘
                    │
        ┌───────────▼──────────┐
        │  Block Storage Layer │
        └──────────────────────┘
```

### Components

1. **Syntactic Parser** - Tokenizes and validates query syntax
2. **Semantic Parser** - Ensures semantic correctness (table/column existence)
3. **Query Executor** - Implements command logic
4. **Buffer Manager** - Manages in-memory blocks (FIFO, 10-block limit)
5. **Table Catalogue** - Maintains metadata for loaded tables
6. **Cursor System** - Provides iterator-like access to table data
7. **Logger** - Records all operations for debugging

---

## 🚀 Installation & Setup

### Prerequisites
```bash
- C++11 or higher
- GNU Make
- Git
```

### Build Instructions
```bash
# Clone the repository
git clone https://github.com/Relational-Database/Relational-Database.git
cd Relational-Database

# Build the project
make

# Run Relational-Database
./Relational-Database
```

### Directory Structure
```
Relational-Database/
├── src/              # Source files
│   ├── executors/    # Command implementations
│   ├── parser/       # Query parsing logic
│   └── ...
├── data/             # Data directory
│   ├── *.csv         # Input CSV files
│   └── temp/         # Temporary block storage
├── docs/             # Documentation
└── Makefile          # Build configuration
```

---

## 📊 Data Format

### Tables (CSV Format)
Tables must be stored as `.csv` files in the `/data` directory.

**Example: `students.csv`**
```csv
StudentID,Name,Age,GPA
1,Alice,20,85
2,Bob,21,90
3,Carol,19,88
```

**Requirements:**
- First row contains column names
- All values must be integers (except column names)
- No duplicate column names
- Every cell must have a value
- No spaces in identifiers

### Matrices (CSV Format)
Matrices are stored as `.csv` files without headers.

**Example: `A.csv` (3×3 matrix)**
```csv
1,2,3
4,5,6
7,8,9
```

**Requirements:**
- Square matrices only (n × n, where n ≤ 10,000)
- First row represents first row of matrix (not headers)
- All values must be integers

---

## 📖 Command Reference

### Table Operations

#### LOAD
Loads a table from CSV file into the system.
```sql
LOAD <table_name>
```
**Example:**
```sql
LOAD Students
```

#### LIST TABLES
Lists all currently loaded tables.
```sql
LIST TABLES
```

#### PRINT
Displays the first 20 rows of a table.
```sql
PRINT <table_name>
```
**Example:**
```sql
PRINT Students
```

#### RENAME
Renames a column in a table.
```sql
RENAME <old_column_name> TO <new_column_name> FROM <table_name>
```
**Example:**
```sql
RENAME Age TO StudentAge FROM Students
```

#### EXPORT
Exports a table back to CSV format in `/data` directory.
```sql
EXPORT <table_name>
```
**Example:**
```sql
EXPORT Students
```

#### CLEAR
Removes a table from the system (without exporting).
```sql
CLEAR <table_name>
```
**Example:**
```sql
CLEAR Students
```

#### QUIT
Clears all tables and exits (without exporting).
```sql
QUIT
```

---

### Matrix Operations

#### LOAD MATRIX
Loads a matrix from CSV file.
```sql
LOAD MATRIX <matrix_name>
```
**Example:**
```sql
LOAD MATRIX A
```

#### PRINT MATRIX
Prints a matrix (first 20×20 if larger).
```sql
PRINT MATRIX <matrix_name>
```
**Example:**
```sql
PRINT MATRIX A
```

#### EXPORT MATRIX
Exports a matrix to CSV format.
```sql
EXPORT MATRIX <matrix_name>
```
**Example:**
```sql
EXPORT MATRIX A
```

#### ROTATE
Rotates a matrix 90° clockwise in-place.
```sql
ROTATE <matrix_name>
```
**Example:**
```sql
ROTATE A
-- Input:  [1 2 3]      Output: [7 4 1]
--         [4 5 6]              [8 5 2]
--         [7 8 9]              [9 6 3]
```

#### CROSSTRANSPOSE
Transposes two matrices and swaps them in-place.
```sql
CROSSTRANSPOSE <matrix_name1> <matrix_name2>
```
**Example:**
```sql
CROSSTRANSPOSE A B
-- A becomes transpose of B
-- B becomes transpose of A
```

#### CHECKANTISYM
Checks if two matrices are anti-symmetric (A = -B^T).
```sql
CHECKANTISYM <matrix_name1> <matrix_name2>
```
**Returns:** `True` or `False`

---

### Relational Algebra

#### SELECT (Selection)
Filters rows based on a condition.
```sql
<new_table> <- SELECT <condition> FROM <table_name>
```
**Conditions:**
- `<column> <op> <column>`
- `<column> <op> <value>`

**Operators:** `>`, `<`, `>=`, `<=`, `==`, `!=`

**Examples:**
```sql
HighGPA <- SELECT GPA >= 85 FROM Students
SameAge <- SELECT Age == StudentAge FROM Students
```

#### PROJECT (Projection)
Selects specific columns.
```sql
<new_table> <- PROJECT <col1>, <col2>, ... FROM <table_name>
```
**Example:**
```sql
Names <- PROJECT StudentID, Name FROM Students
```

#### CROSS (Cartesian Product)
Computes cross product of two tables.
```sql
<new_table> <- CROSS <table1> <table2>
```
**Example:**
```sql
AllPairs <- CROSS Students Courses
-- If same table: A1_col, A2_col naming
```

---

### Advanced Queries

#### SORT (External Sorting)
Sorts a table in-place using external merge sort.
```sql
SORT <table_name> BY <col1>, <col2>, ... IN <ASC|DESC>, <ASC|DESC>, ...
```
**Constraints:** 10-block buffer limit

**Example:**
```sql
SORT Students BY GPA, Age IN DESC, ASC
```

#### ORDER BY
Creates a sorted copy of a table.
```sql
<result_table> <- ORDER BY <column> <ASC|DESC> ON <table_name>
```
**Example:**
```sql
SortedStudents <- ORDER BY GPA DESC ON Students
```

#### GROUP BY
Groups rows and applies aggregate functions.
```sql
<result_table> <- GROUP BY <column> FROM <table_name> 
                  HAVING <AGG(column)> <op> <value> 
                  RETURN <AGG(column)>
```
**Aggregates:** MAX, MIN, COUNT, SUM, AVG

**Example:**
```sql
DeptAvg <- GROUP BY DepartmentID FROM Employees 
           HAVING AVG(Salary) > 50000 
           RETURN MAX(Salary)
```

#### JOIN (Hash Join)
Performs equi-join using hash partitioning.
```sql
<result_table> <- JOIN <table1>, <table2> ON <col1>, <col2>
```
**Example:**
```sql
Enrolled <- JOIN Students, Courses ON StudentID, RollNo
```

---

### Indexing Operations

#### SEARCH (Indexed Selection)
Optimized selection using indexes.
```sql
<result_table> <- SEARCH FROM <table_name> WHERE <condition>
```
**Example:**
```sql
TopStudents <- SEARCH FROM Students WHERE GPA >= 90
```

#### INSERT
Inserts a new row into a table.
```sql
INSERT INTO <table_name> (col1=val1, col2=val2, ...)
```
**Example:**
```sql
INSERT INTO Students (StudentID=4, Name=42, Age=22, GPA=87)
-- Unspecified columns default to 0
```

#### UPDATE
Updates rows matching a condition.
```sql
UPDATE <table_name> WHERE <condition> SET <column>=<value>
```
**Example:**
```sql
UPDATE Students WHERE GPA < 50 SET GPA=50
```

#### DELETE
Deletes rows matching a condition.
```sql
DELETE FROM <table_name> WHERE <condition>
```
**Example:**
```sql
DELETE FROM Students WHERE GPA < 40
```

---

### Batch Execution

#### SOURCE
Executes all queries from a `.ra` file.
```sql
SOURCE <filename>
```
**Example:**
```sql
SOURCE TestQueries
-- Executes all queries in data/TestQueries.ra
```



## 💡 Usage Examples

### Example 1: Student Database
```sql
-- Load and explore data
LOAD Students
PRINT Students
LIST TABLES

-- Find high performers
HighGPA <- SELECT GPA >= 85 FROM Students

-- Sort by multiple columns
SORT Students BY GPA, Age IN DESC, ASC

-- Export results
EXPORT Students
```

### Example 2: Employee Analysis
```sql
-- Load employee data
LOAD Employees

-- Department-wise salary analysis
DeptStats <- GROUP BY DepartmentID FROM Employees 
             HAVING AVG(Salary) > 50000 
             RETURN MAX(Salary)

-- Join with department info
EmpDept <- JOIN Employees, Departments ON DeptID, DeptID

PRINT EmpDept
EXPORT EmpDept
```

### Example 3: Matrix Operations
```sql
-- Load matrices
LOAD MATRIX A
LOAD MATRIX B

-- Check relationship
CHECKANTISYM A B

-- Rotate and swap
ROTATE A
CROSSTRANSPOSE A B

-- Export results
EXPORT MATRIX A
EXPORT MATRIX B
```

### Example 4: Batch Processing
```sql
-- Create queries.ra file with:
-- LOAD Students
-- TopStudents <- SEARCH FROM Students WHERE GPA >= 90
-- EXPORT TopStudents

-- Execute batch
SOURCE queries
```

---

## ⚙️ Technical Specifications

### Memory Constraints
- **Buffer Size:** 10 blocks maximum
- **In-place Operations:** 2 extra temporary blocks allowed
- **External Sorting:** K-way merge with 10-block buffer

### Data Constraints
- **Data Type:** Integers only
- **Matrix Size:** n × n where n ≤ 10,000
- **Identifiers:** No spaces allowed
- **Column Names:** Must be unique per table

### Storage Model
- **Block-based storage** in `/data/temp/`
- **CSV export** to `/data/`
- **FIFO buffer management**
- **Cursor-based table access**

### Performance Characteristics
- **External Sorting:** O(n log n) with limited memory
- **Hash Join:** O(n + m) expected time
- **Indexed Search:** O(log n) for B+ Tree
- **Sequential Scan:** O(n/B) blocks

---

## 🔧 Implementation Details

### Cursor System
Cursors provide iterator-like access to table data:
```cpp
Cursor cursor(tableName, pageIndex);
vector<int> row = cursor.getNext();
```

### Buffer Manager
- FIFO eviction policy
- 10-block capacity
- Automatic block loading/eviction
- Page-based I/O

### Query Execution Flow
1. **Parse** → Syntactic validation
2. **Validate** → Semantic checking
3. **Execute** → Command implementation
4. **Log** → Operation logging


---

## 📚 References
- **Course:** Data Systems, IIIT Hyderabad
- **Textbook:** Database Systems - Elmasri & Navathe (Chapter 18: External Sorting)

---

## 🙏 Acknowledgments

Built as part of the Data Systems course (Spring 2025) at IIIT Hyderabad under the guidance of course instructors and teaching assistants.

---

**Note:** This is an educational project. Relational-Database demonstrates database fundamentals but lacks features required for production use (transactions, concurrency, security, complex data types, etc.).


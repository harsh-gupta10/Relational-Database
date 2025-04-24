

---

#  We have implemented clustring based Secondary Index: 

## 🔍 Purpose
Creates a **secondary index** on a specified column to optimize queries on non-primary key attributes by mapping column values to their record locations.

---

## 🧱 Index Structure

- **Two-Level Index**:
  - **Index Files**: Map each distinct value → list of BP (Block Pointer) files.
  - **BP Files**: Store (pageNo, recordNo) pairs for each value.
- **Sorted Merge Strategy**: Handles large data via batched, sorted temp files merged into final index.

---

## ⚙️ Workflow

1. **Scan Table**:
   - Extract (value, pageNo, recordNo) for target column.
   - Sort in batches and write to temp files.

2. **Merge Phase**:
   - Merge temp files using a min-heap.
   - Group records by value and write to BP files.
   - Create index entries for each value.

3. **Finalization**:
   - Write index files, update in-memory index via `readIndex()`.

---

## 📌 Key Parameters

| Constant | Value | Description |
|----------|-------|-------------|
| `MAX_DISTINCT_VALUES_PER_INDEX_BLOCK` | 100   | Max values per index file |
| `MAX_RECORDS_PER_BP_BLOCK`           | 1000  | Max pointers per BP file |
| `BATCH_SIZE`                         | 10000 | Temp file buffer size     |

---

## ✅ Output

- Multiple **index** + **BP files** .
- Updated in-memory index for fast access.





Here’s a concise Markdown summary of the `executeSEARCH()` function:

---

# 🔍 `SEARCH()` Summary

## 🧠 Purpose
Performs a **search query** on a table using a **secondary index** to efficiently find records matching a condition (e.g., `column = value`, `column > value`, etc.).

---

## ⚙️ Steps

1. **Extract Query Info**:
   - Read `relation`, `column`, `operator`, and `value` from `parsedQuery`.

2. **Validate Table & Column**:
   - Ensure source table exists and column is valid.

3. **Index Handling**:
   - If **index doesn't exist** → create it via `createIndex()`.
   - Else → load existing index via `readIndex()`.

4. **Search Matching BP Files**:
   - Use `findMatchingBPFiles(operator, value)` to get relevant Block Pointer (BP) files.

5. **Fetch & Filter Rows**:
   - For each BP file:
     - Read (pageNo, recordNo) pairs.
     - Retrieve rows from `bufferManager`.
     - Add matching rows to a **new result table**.

6. **Finalize**:
   - Blockify and register the result table.
   - Display match count.

---

## 📁 File I/O

- **Index file**: `../data/indices/{relation}_{column}_Indexfile_0`
- **BP files**: Read from matching files for record locations.

---


Here’s a concise Markdown summary of the `executeDELETE()` function:

---

# 🗑️ `DELETE()` Summary

## 🧠 Purpose
Deletes records from a table based on a condition (e.g., `column < value`).  
Uses a **secondary index** if available for efficient deletion, else falls back to a **linear scan**.

---

## ⚙️ Steps

1. **Extract Query Info**:
   - Get `table`, `column`, `operator`, and `value` from `parsedQuery`.

2. **Validation**:
   - Ensure table and column exist.

3. **Negate Condition**:
   - Determine condition to **keep** records (e.g., `!=` if deleting `==`).

4. **Check for Secondary Index**:
   - If exists → use it.
   - Else → log fallback to linear scan.

5. **Create Temp Table**:
   - Holds records that **do not match** the delete condition.

6. **Copy Matching Records**:
   - **If index exists**:
     - Use index to get matching BP files.
     - Fetch & copy rows that satisfy the *negated* condition.
   - **If no index**:
     - Linear scan and conditionally copy rows.

7. **Replace Table**:
   - Drop original.
   - Rename temp → new table.
   - Copy temp rows → final table.
   - Finalize and insert it into catalog.

8. **Rebuild Index**:
   - Recreate secondary index for the updated table.

9. **Cleanup**:
   - Clear buffer pool.
   - Print summary of rows deleted.

---

## ✅ Output

- Updated table with unwanted records removed.
- Secondary index rebuilt.
- Printed log of deletion count.








## Contribution

- **Harsh Gupta**: Implementation of secondry index, Search , delete.
- **Aditya Garg**: .
- **Ishan Gupta**: .
#include "global.h"

Cursor::Cursor(string tableName, int pageIndex)
{
    logger.log("Cursor::Cursor");
    this->page = bufferManager.getPage(tableName, pageIndex);
    this->pagePointer = 0;
    this->tableName = tableName;
    this->pageIndex = pageIndex;
}

/**
 * @brief This function reads the next row from the page. The index of the
 * current row read from the page is indicated by the pagePointer(points to row
 * in page the cursor is pointing to).
 *
 * @return vector<int> 
 */
vector<int> Cursor::getNext()
{
  // cout << "DEBUG: Current Page Index: " << this->pageIndex
  //      << ", Page Pointer: " << this->pagePointer << endl;

  vector<int> result = this->page.getRow(this->pagePointer);

  // cout << "DEBUG: Row retrieved: ";
  // for (int val : result)
  // {
  //   cout << val << " ";
  // }
  // cout << endl;

  this->pagePointer++;

  if (result.empty())
  {
    // cout << "DEBUG: Empty row encountered" << endl;

    tableCatalogue.getTable(this->tableName)->getNextPage(this);

    // cout << "DEBUG: After getNextPage - New Page Index: " << this->pageIndex
        //  << ", Page Pointer: " << this->pagePointer << endl;

    if (!this->pagePointer)
    {
      result = this->page.getRow(this->pagePointer);
      this->pagePointer++;

      // cout << "DEBUG: New row after page change: ";
      // for (int val : result)
      // {
      //   cout << val << " ";
      // }
      // cout << endl;
    }
  }
  return result;
}
/**
 * @brief Function that loads Page indicated by pageIndex. Now the cursor starts
 * reading from the new page.
 *
 * @param pageIndex 
 */
void Cursor::nextPage(int pageIndex)
{
    logger.log("Cursor::nextPage");
    this->page = bufferManager.getPage(this->tableName, pageIndex);
    this->pageIndex = pageIndex;
    this->pagePointer = 0;
}
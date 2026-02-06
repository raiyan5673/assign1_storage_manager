#include "storage_mgr.h"
#include "dberror.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/************************************************************
 *                    STORAGE MANAGER                       *
 ************************************************************/

/* Initialize storage manager */
void initStorageManager (void)
{
    /* Nothing to initialize for Assignment 1 */
}

/* Create a new page file with one empty page */
RC createPageFile (char *fileName)
{
    FILE *fp = fopen(fileName, "wb");
    if (fp == NULL)
        return RC_FILE_NOT_FOUND;

    /* Allocate one empty page */
    char *emptyPage = (char *) calloc(PAGE_SIZE, sizeof(char));
    if (emptyPage == NULL)
    {
        fclose(fp);
        return RC_WRITE_FAILED;
    }

    fwrite(emptyPage, sizeof(char), PAGE_SIZE, fp);

    free(emptyPage);
    fclose(fp);

    return RC_OK;
}

/* Open an existing page file */
RC openPageFile (char *fileName, SM_FileHandle *fHandle)
{
    if (fHandle == NULL)
        return RC_FILE_HANDLE_NOT_INIT;

    FILE *fp = fopen(fileName, "rb+");
    if (fp == NULL)
        return RC_FILE_NOT_FOUND;

    /* Determine file size */
    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    int totalPages = fileSize / PAGE_SIZE;

    fHandle->fileName = fileName;
    fHandle->totalNumPages = totalPages;
    fHandle->curPagePos = 0;
    fHandle->mgmtInfo = fp;

    return RC_OK;
}

/* Close an open page file */
RC closePageFile (SM_FileHandle *fHandle)
{
    if (fHandle == NULL || fHandle->mgmtInfo == NULL)
        return RC_FILE_HANDLE_NOT_INIT;

    fclose((FILE *) fHandle->mgmtInfo);
    fHandle->mgmtInfo = NULL;

    return RC_OK;
}

/* Destroy a page file */
RC destroyPageFile (char *fileName)
{
    if (remove(fileName) != 0)
        return RC_FILE_NOT_FOUND;

    return RC_OK;
}

/************************************************************
 *                    READ OPERATIONS                       *
 ************************************************************/

/* Read a specific block */
RC readBlock (int pageNum, SM_FileHandle *fHandle, SM_PageHandle memPage)
{
    if (fHandle == NULL || fHandle->mgmtInfo == NULL)
        return RC_FILE_HANDLE_NOT_INIT;

    if (pageNum < 0 || pageNum >= fHandle->totalNumPages)
        return RC_READ_NON_EXISTING_PAGE;

    FILE *fp = (FILE *) fHandle->mgmtInfo;
    fseek(fp, pageNum * PAGE_SIZE, SEEK_SET);
    fread(memPage, sizeof(char), PAGE_SIZE, fp);

    fHandle->curPagePos = pageNum;

    return RC_OK;
}

/* Get current block position */
int getBlockPos (SM_FileHandle *fHandle)
{
    return fHandle->curPagePos;
}

/* Read first block */
RC readFirstBlock (SM_FileHandle *fHandle, SM_PageHandle memPage)
{
    return readBlock(0, fHandle, memPage);
}

/* Read previous block */
RC readPreviousBlock (SM_FileHandle *fHandle, SM_PageHandle memPage)
{
    int prevPage = fHandle->curPagePos - 1;
    return readBlock(prevPage, fHandle, memPage);
}

/* Read current block */
RC readCurrentBlock (SM_FileHandle *fHandle, SM_PageHandle memPage)
{
    return readBlock(fHandle->curPagePos, fHandle, memPage);
}

/* Read next block */
RC readNextBlock (SM_FileHandle *fHandle, SM_PageHandle memPage)
{
    int nextPage = fHandle->curPagePos + 1;
    return readBlock(nextPage, fHandle, memPage);
}

/* Read last block */
RC readLastBlock (SM_FileHandle *fHandle, SM_PageHandle memPage)
{
    return readBlock(fHandle->totalNumPages - 1, fHandle, memPage);
}

/************************************************************
 *                    WRITE OPERATIONS                      *
 ************************************************************/

/* Write a block to a specific page */
RC writeBlock (int pageNum, SM_FileHandle *fHandle, SM_PageHandle memPage)
{
    if (fHandle == NULL || fHandle->mgmtInfo == NULL)
        return RC_FILE_HANDLE_NOT_INIT;

    if (pageNum < 0 || pageNum >= fHandle->totalNumPages)
        return RC_WRITE_FAILED;

    FILE *fp = (FILE *) fHandle->mgmtInfo;
    fseek(fp, pageNum * PAGE_SIZE, SEEK_SET);
    fwrite(memPage, sizeof(char), PAGE_SIZE, fp);
    fflush(fp);

    fHandle->curPagePos = pageNum;

    return RC_OK;
}

/* Write to current block */
RC writeCurrentBlock (SM_FileHandle *fHandle, SM_PageHandle memPage)
{
    return writeBlock(fHandle->curPagePos, fHandle, memPage);
}

/* Append an empty block to the file */
RC appendEmptyBlock (SM_FileHandle *fHandle)
{
    if (fHandle == NULL || fHandle->mgmtInfo == NULL)
        return RC_FILE_HANDLE_NOT_INIT;

    FILE *fp = (FILE *) fHandle->mgmtInfo;
    fseek(fp, 0, SEEK_END);

    char *emptyPage = (char *) calloc(PAGE_SIZE, sizeof(char));
    fwrite(emptyPage, sizeof(char), PAGE_SIZE, fp);
    free(emptyPage);

    fHandle->totalNumPages++;

    return RC_OK;
}

/* Ensure the file has at least numberOfPages pages */
RC ensureCapacity (int numberOfPages, SM_FileHandle *fHandle)
{
    if (fHandle == NULL || fHandle->mgmtInfo == NULL)
        return RC_FILE_HANDLE_NOT_INIT;

    while (fHandle->totalNumPages < numberOfPages)
    {
        appendEmptyBlock(fHandle);
    }

    return RC_OK;
}

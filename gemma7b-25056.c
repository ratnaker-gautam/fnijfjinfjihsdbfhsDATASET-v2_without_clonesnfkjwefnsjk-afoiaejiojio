//Gemma-7B DATASET v1.0 Category: Disk space analyzer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#define BLOCK_SIZE 4096
#define FILE_SIZE_OFFSET 12

typedef struct FileEntry
{
    char name[256];
    long size;
    struct FileEntry* next;
} FileEntry;

typedef struct DirectoryEntry
{
    char name[256];
    struct DirectoryEntry* next;
    FileEntry** files;
} DirectoryEntry;

DirectoryEntry* root = NULL;

void AnalyzeSpace()
{
    DirectoryEntry* currentDir = root;
    while (currentDir)
    {
        AnalyzeSpaceForDir(currentDir);
        currentDir = currentDir->next;
    }
}

void AnalyzeSpaceForDir(DirectoryEntry* dir)
{
    FileEntry* file = dir->files;
    while (file)
    {
        long fileSize = file->size;
        long blocksUsed = fileSize / BLOCK_SIZE;
        long remainingBlocks = blocksUsed * BLOCK_SIZE - fileSize;
        printf("%s: %ld blocks used, %ld blocks remaining\n", file->name, blocksUsed, remainingBlocks);
        file = file->next;
    }
}

int main()
{
    AnalyzeSpace();
    return 0;
}
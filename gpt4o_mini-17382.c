//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define BLOCK_SIZE 512
#define MAX_BLOCKS 50

typedef struct {
    char filename[MAX_FILENAME];
    int size;
    int blocks[MAX_BLOCKS];
    int isActive;
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

typedef struct {
    int blockSize;
    int totalBlocks;
    int freeBlocks;
} Disk;

Disk disk;
FileSystem fs;

void initializeFileSystem(int blockSize, int totalBlocks) {
    disk.blockSize = blockSize;
    disk.totalBlocks = totalBlocks;
    disk.freeBlocks = totalBlocks;
    fs.fileCount = 0;

    for (int i = 0; i < MAX_FILES; i++) {
        fs.files[i].isActive = 0;
    }
}

void listFiles() {
    printf("\nFiles in the file system:\n");
    for (int i = 0; i < fs.fileCount; i++) {
        if (fs.files[i].isActive) {
            printf("Filename: %s, Size: %d bytes\n", fs.files[i].filename, fs.files[i].size);
        }
    }
}

int allocateBlocks(int size) {
    int blocksNeeded = (size + disk.blockSize - 1) / disk.blockSize;
    if (blocksNeeded <= disk.freeBlocks) {
        int allocatedBlocks = 0;
        for (int i = 0; i < MAX_BLOCKS; i++) {
            if (allocatedBlocks < blocksNeeded) {
                fs.files[fs.fileCount].blocks[allocatedBlocks++] = i;
                disk.freeBlocks--;
            }
        }
        return allocatedBlocks;
    } else {
        return -1; // Not enough space
    }
}

void createFile(char *filename, int size) {
    if (fs.fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }

    for (int i = 0; i < fs.fileCount; i++) {
        if (strcmp(fs.files[i].filename, filename) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    int allocatedBlocks = allocateBlocks(size);
    if (allocatedBlocks == -1) {
        printf("Error: Not enough space on disk to create file.\n");
        return;
    }

    File newFile;
    strcpy(newFile.filename, filename);
    newFile.size = size;
    newFile.isActive = 1;
    
    fs.files[fs.fileCount] = newFile;
    fs.fileCount++;
    printf("File '%s' created successfully.\n", filename);
}

void deleteFile(char *filename) {
    for (int i = 0; i < fs.fileCount; i++) {
        if (strcmp(fs.files[i].filename, filename) == 0 && fs.files[i].isActive) {
            fs.files[i].isActive = 0; // Mark file as inactive
            int blocksToFree = (fs.files[i].size + disk.blockSize - 1) / disk.blockSize;
            disk.freeBlocks += blocksToFree;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File not found.\n");
}

void displayDiskInfo() {
    printf("\nDisk Information:\n");
    printf("Block Size: %d bytes\n", disk.blockSize);
    printf("Total Blocks: %d\n", disk.totalBlocks);
    printf("Free Blocks: %d\n", disk.freeBlocks);
}

int main() {
    initializeFileSystem(BLOCK_SIZE, MAX_BLOCKS);

    int option;
    char filename[MAX_FILENAME];
    int size;

    do {
        printf("\nFile System Simulation Menu:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. List Files\n");
        printf("4. Display Disk Info\n");
        printf("0. Exit\n");
        printf("Select an option: ");
        scanf("%d", &option);
        getchar(); // consume newline

        switch (option) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // remove newline
                printf("Enter file size in bytes: ");
                scanf("%d", &size);
                createFile(filename, size);
                break;

            case 2:
                printf("Enter filename to delete: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // remove newline
                deleteFile(filename);
                break;

            case 3:
                listFiles();
                break;

            case 4:
                displayDiskInfo();
                break;

            case 0:
                printf("Exiting the file system simulation.\n");
                break;

            default:
                printf("Invalid option! Please choose again.\n");
        }
    } while (option != 0);

    return 0;
}
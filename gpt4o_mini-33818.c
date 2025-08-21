//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define FILE_NAME_LENGTH 256

typedef struct {
    char name[FILE_NAME_LENGTH];
    unsigned long size;
    unsigned long startBlock;
} FileMetadata;

typedef struct {
    FileMetadata files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
}

void addFile(FileSystem *fs, const char *name, unsigned long size, unsigned long startBlock) {
    if (fs->fileCount < MAX_FILES) {
        strncpy(fs->files[fs->fileCount].name, name, FILE_NAME_LENGTH);
        fs->files[fs->fileCount].size = size;
        fs->files[fs->fileCount].startBlock = startBlock;
        fs->fileCount++;
    } else {
        fprintf(stderr, "Error: Maximum file limit reached\n");
    }
}

void printFileSystem(FileSystem *fs) {
    for (int i = 0; i < fs->fileCount; i++) {
        printf("File: %s, Size: %lu bytes, Start Block: %lu\n", 
                fs->files[i].name, fs->files[i].size, fs->files[i].startBlock);
    }
}

void readDataFromDisk(const char *diskPath, unsigned long startBlock, unsigned long size, char *buffer) {
    int disk = open(diskPath, O_RDONLY);
    if (disk < 0) {
        perror("Error opening disk");
        return;
    }

    lseek(disk, startBlock * BLOCK_SIZE, SEEK_SET);
    read(disk, buffer, size);
    close(disk);
}

void recoverFile(const char *diskPath, const FileMetadata *fileData) {
    char *buffer = malloc(fileData->size);
    if (buffer == NULL) {
        fprintf(stderr, "Error allocating memory\n");
        return;
    }

    readDataFromDisk(diskPath, fileData->startBlock, fileData->size, buffer);

    FILE *outFile = fopen(fileData->name, "wb");
    if (outFile == NULL) {
        free(buffer);
        fprintf(stderr, "Error creating file: %s\n", fileData->name);
        return;
    }

    fwrite(buffer, 1, fileData->size, outFile);
    fclose(outFile);
    free(buffer);
    
    printf("Recovered file: %s, Size: %lu bytes\n", fileData->name, fileData->size);
}

void recoverAllFiles(const char *diskPath, FileSystem *fs) {
    for (int i = 0; i < fs->fileCount; i++) {
        recoverFile(diskPath, &fs->files[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *diskPath = argv[1];
    FileSystem fs;
    initializeFileSystem(&fs);

    // Mock data for file system
    addFile(&fs, "recovered_file1.txt", 1024, 2);
    addFile(&fs, "recovered_file2.txt", 2048, 5);
    addFile(&fs, "recovered_file3.txt", 4096, 10);

    printFileSystem(&fs);
    recoverAllFiles(diskPath, &fs);

    return EXIT_SUCCESS;
}
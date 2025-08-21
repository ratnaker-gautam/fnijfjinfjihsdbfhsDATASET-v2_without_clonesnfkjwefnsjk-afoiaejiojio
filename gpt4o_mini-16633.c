//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define FILE_NAME_SIZE 256

typedef struct {
    char fileName[FILE_NAME_SIZE];
    long size;
    long startBlock;
} File;

int readDiskBlock(int diskFD, void *buffer, long blockNumber) {
    lseek(diskFD, blockNumber * BLOCK_SIZE, SEEK_SET);
    return read(diskFD, buffer, BLOCK_SIZE);
}

void listRecoveredFiles(File *files, int count) {
    printf("\nRecovered Files:\n");
    for (int i = 0; i < count; i++) {
        printf("%s (Size: %ld bytes, Start Block: %ld)\n", files[i].fileName, files[i].size, files[i].startBlock);
    }
}

void recoverFile(int diskFD, File *file) {
    char *buffer = (char *)malloc(file->size);
    long blocksNeeded = (file->size + BLOCK_SIZE - 1) / BLOCK_SIZE;

    // Read the file from the disk in blocks
    for (long block = 0; block < blocksNeeded; block++) {
        readDiskBlock(diskFD, buffer + (block * BLOCK_SIZE), file->startBlock + block);
    }

    // Write recovered file to disk
    FILE *outputFile = fopen(file->fileName, "wb");
    if (outputFile) {
        fwrite(buffer, 1, file->size, outputFile);
        fclose(outputFile);
        printf("Recovered: %s\n", file->fileName);
    } else {
        perror("Error writing recovered file");
    }

    free(buffer);
}

int findDeletedFiles(int diskFD, File *files) {
    char block[BLOCK_SIZE];
    int count = 0;

    // Simple heuristic: Look for blocks that start with a file signature
    for (long blockNumber = 0; blockNumber < 10000; blockNumber++) { // Assume 10,000 blocks to scan
        if (readDiskBlock(diskFD, block, blockNumber) != BLOCK_SIZE) {
            break; // Reached end of file
        }

        // Fake heuristic for demonstration (looking for "FILENAME:")
        if (strncmp(block, "FILENAME:", 9) == 0) {
            sscanf(block + 9, "%s %ld", files[count].fileName, &files[count].size);
            files[count].startBlock = blockNumber;
            count++;
        }

        if (count >= MAX_FILES) {
            break; // Reached max file limit
        }
    }

    return count;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk-image-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int diskFD = open(argv[1], O_RDONLY);
    if (diskFD < 0) {
        perror("Error opening disk image");
        return EXIT_FAILURE;
    }

    File recoveredFiles[MAX_FILES];

    // Find deleted files
    int fileCount = findDeletedFiles(diskFD, recoveredFiles);
    if (fileCount > 0) {
        listRecoveredFiles(recoveredFiles, fileCount);

        // Recover each file
        for (int i = 0; i < fileCount; i++) {
            recoverFile(diskFD, &recoveredFiles[i]);
        }
    } else {
        printf("No deleted files found.\n");
    }

    close(diskFD);
    return EXIT_SUCCESS;
}
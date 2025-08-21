//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define FILENAME_LENGTH 255

typedef struct {
    char filename[FILENAME_LENGTH];
    long startBlock;
    long fileSize;
} FileRecord;

void displayHelp() {
    printf("=== Simple Data Recovery Tool ===\n");
    printf("Usage: ./data_recovery <disk_image>\n");
    printf("This tool scans a disk image for deleted text files and attempts to recover them.\n");
    printf("=================================\n");
}

int isTextFile(const char *filename) {
    // Check if the file extension is .txt
    const char *ext = strrchr(filename, '.');
    return (ext != NULL && strcmp(ext, ".txt") == 0);
}

void recoverFile(const char *diskImage, FileRecord *file) {
    FILE *image = fopen(diskImage, "rb");
    if (!image) {
        perror("Failed to open disk image");
        return;
    }

    fseek(image, file->startBlock * BLOCK_SIZE, SEEK_SET);
    char *buffer = (char *)malloc(file->fileSize);
    if (!buffer) {
        perror("Memory allocation error");
        fclose(image);
        return;
    }

    fread(buffer, 1, file->fileSize, image);
    fclose(image);

    // Create the recovered file
    FILE *recoveredFile = fopen(file->filename, "wb");
    if (!recoveredFile) {
        perror("Failed to create recovered file");
        free(buffer);
        return;
    }

    fwrite(buffer, 1, file->fileSize, recoveredFile);
    fclose(recoveredFile);

    printf("Recovered file: %s (%ld bytes)\n", file->filename, file->fileSize);
    free(buffer);
}

void scanDiskImage(const char *diskImage) {
    FILE *image = fopen(diskImage, "rb");
    if (!image) {
        perror("Failed to open disk image");
        return;
    }

    printf("Scanning disk image for deleted files...\n");

    FileRecord files[MAX_FILES];
    int fileCount = 0;
    char tempFilename[FILENAME_LENGTH];

    while (fileCount < MAX_FILES) {
        // Simulate reading a block for a file record
        long block = ftell(image);
        if (block < 0) break;

        // In a real data recovery scenario, we might read file metadata or an indicator of deletion
        // For this example, we'll make up a file record
        snprintf(tempFilename, sizeof(tempFilename), "recovered_file_%d.txt", fileCount + 1);
        files[fileCount].startBlock = block / BLOCK_SIZE + 1;  // Next block
        files[fileCount].fileSize = BLOCK_SIZE; // Simulating a fixed-size recovered file
        strcpy(files[fileCount].filename, tempFilename);
        
        // Only recover those filenames which are text files
        if (isTextFile(files[fileCount].filename)) {
            recoverFile(diskImage, &files[fileCount]);
        }

        fileCount++;
        fseek(image, BLOCK_SIZE, SEEK_CUR); // Move to the next block
    }

    fclose(image);
    printf("Scanning complete. %d files potentially recovered.\n", fileCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayHelp();
        return 1;
    }

    const char *diskImage = argv[1];
    scanDiskImage(diskImage);

    return 0;
}
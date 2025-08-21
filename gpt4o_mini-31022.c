//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define FILE_SIGNATURE "RECOVER"

typedef struct {
    char filename[30];
    long offset;
    long size;
} File;

File recoveredFiles[MAX_FILES];
int fileCount = 0;

void recoverFile(const char *imagePath, long offset, long size) {
    char buffer[BLOCK_SIZE];
    FILE *image = fopen(imagePath, "rb");
    if (!image) {
        fprintf(stderr, "Cannot open disk image.\n");
        return;
    }

    fseek(image, offset, SEEK_SET);
    FILE *outFile = fopen("recovered_file.dat", "wb");
    if (!outFile) {
        fprintf(stderr, "Cannot create recovery file.\n");
        fclose(image);
        return;
    }
    
    long bytesRead = 0;
    while (bytesRead < size) {
        size_t bytesToRead = (size - bytesRead) < BLOCK_SIZE ? (size - bytesRead) : BLOCK_SIZE;
        fread(buffer, 1, bytesToRead, image);
        fwrite(buffer, 1, bytesToRead, outFile);
        bytesRead += bytesToRead;
    }

    fclose(outFile);
    fclose(image);
    printf("Recovered file at offset %ld with size %ld bytes.\n", offset, size);
}

void scanDiskImage(const char *imagePath) {
    char buffer[BLOCK_SIZE];
    FILE *image = fopen(imagePath, "rb");
    if (!image) {
        fprintf(stderr, "Cannot open disk image.\n");
        exit(1);
    }

    while (fread(buffer, 1, BLOCK_SIZE, image) == BLOCK_SIZE) {
        if (strstr(buffer, FILE_SIGNATURE)) {
            // Assuming that the following bytes give us the file info
            long offset = ftell(image) - BLOCK_SIZE; // Correct with the offset calculation 
            long size = BLOCK_SIZE * 2; // Just an example of file size, it could be another logic
            snprintf(recoveredFiles[fileCount].filename, sizeof(recoveredFiles[fileCount].filename), "file_%d.dat", fileCount + 1);
            recoveredFiles[fileCount].offset = offset;
            recoveredFiles[fileCount].size = size;
            fileCount++;
            if (fileCount >= MAX_FILES) break; // Prevent exceeding maximum files
        }
    }

    fclose(image);
}

void displayRecoveredFiles() {
    for (int i = 0; i < fileCount; i++) {
        printf("Recovered: %s, Offset: %ld, Size: %ld\n", 
                recoveredFiles[i].filename, 
                recoveredFiles[i].offset, 
                recoveredFiles[i].size);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image>\n", argv[0]);
        return 1;
    }

    scanDiskImage(argv[1]);
    displayRecoveredFiles();

    for (int i = 0; i < fileCount; i++) {
        recoverFile(argv[1], recoveredFiles[i].offset, recoveredFiles[i].size);
    }

    return 0;
}
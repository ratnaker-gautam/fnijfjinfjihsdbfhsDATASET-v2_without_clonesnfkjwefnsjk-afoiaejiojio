//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define PATH_MAX 4096

typedef struct {
    char filename[256];
    long fileSize;
} FileInfo;

void printError(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void recoverFile(int disk, long offset, const char *filename, long size) {
    char buffer[BLOCK_SIZE];
    int outFile;
    
    outFile = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (outFile < 0) {
        printError("Error creating output file");
    }

    lseek(disk, offset, SEEK_SET);
    
    long bytesRead = 0;
    while (bytesRead < size) {
        int result = read(disk, buffer, BLOCK_SIZE);
        if (result < 0) {
            printError("Error reading disk");
        }
        write(outFile, buffer, result);
        bytesRead += result;
    }
    
    close(outFile);
    printf("Recovered file: %s (Size: %ld bytes)\n", filename, size);
}

void scanDisk(int disk) {
    char buffer[BLOCK_SIZE];
    long offset = 0;
    FileInfo files[MAX_FILES];
    int numFiles = 0;

    while (lseek(disk, offset, SEEK_SET) >= 0 && numFiles < MAX_FILES) {
        int bytesRead = read(disk, buffer, BLOCK_SIZE);
        if (bytesRead <= 0) {
            if (bytesRead < 0) {
                printError("Error reading disk");
            }
            break; // End of file
        }

        // Simple signature-based recovery (e.g., checks for specific file-type signatures)
        if (buffer[0] == 0xFF && buffer[1] == 0xD8) { // Example: JPEG file signature
            snprintf(files[numFiles].filename, sizeof(files[numFiles].filename), "recovered_%ld.jpg", numFiles);
            files[numFiles].fileSize = BLOCK_SIZE; // Placeholder for file size
            recoverFile(disk, offset, files[numFiles].filename, files[numFiles].fileSize);
            numFiles++;
        } else if (buffer[0] == 0x42 && buffer[1] == 0x4D) { // BMP file signature
            snprintf(files[numFiles].filename, sizeof(files[numFiles].filename), "recovered_%ld.bmp", numFiles);
            files[numFiles].fileSize = BLOCK_SIZE; // Placeholder for file size
            recoverFile(disk, offset, files[numFiles].filename, files[numFiles].fileSize);
            numFiles++;
        }

        offset += BLOCK_SIZE;
    }

    printf("Total files recovered: %d\n", numFiles);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int disk = open(argv[1], O_RDONLY);
    if (disk < 0) {
        printError("Error opening disk image");
    }

    scanDisk(disk);

    close(disk);
    return EXIT_SUCCESS;
}
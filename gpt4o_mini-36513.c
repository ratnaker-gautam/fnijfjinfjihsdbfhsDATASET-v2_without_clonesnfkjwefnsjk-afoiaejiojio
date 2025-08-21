//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define FILE_NAME_LENGTH 255

typedef struct {
    char filename[FILE_NAME_LENGTH];
    off_t offset;
    size_t size;
} RecoverableFile;

void scanDiskForFiles(const char *diskPath, RecoverableFile *files, int *fileCount) {
    int fd = open(diskPath, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open disk for reading");
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[BLOCK_SIZE];
    ssize_t bytesRead;
    
    off_t currentOffset = 0;
    *fileCount = 0;

    while ((bytesRead = read(fd, buffer, BLOCK_SIZE)) > 0) {
        for (int i = 0; i < bytesRead - 4; i++) {
            // Simple signature check for "FILE" as a hypothetical file identifier
            if (buffer[i] == 'F' && buffer[i + 1] == 'I' && buffer[i + 2] == 'L' && buffer[i + 3] == 'E') {
                // Assume a file starts in the next byte after the signature
                size_t fileSize = (size_t)(buffer[i + 4] + (buffer[i + 5] << 8) +
                                            (buffer[i + 6] << 16) + (buffer[i + 7] << 24));
                if (*fileCount < MAX_FILES) {
                    snprintf(files[*fileCount].filename, FILE_NAME_LENGTH, "recovered_file_%d.bin", *fileCount);
                    files[*fileCount].offset = currentOffset + i + 4;  // Move forward past "FILE" identifier
                    files[*fileCount].size = fileSize;
                    (*fileCount)++;
                }
            }
        }
        currentOffset += bytesRead;
    }

    close(fd);
}

void recoverFiles(const char *diskPath, RecoverableFile *files, int fileCount) {
    for (int i = 0; i < fileCount; i++) {
        int fd = open(diskPath, O_RDONLY);
        if (fd < 0) {
            perror("Failed to open disk for reading");
            exit(EXIT_FAILURE);
        }

        unsigned char *buffer = malloc(files[i].size);
        if (buffer == NULL) {
            perror("Failed to allocate memory for file recovery");
            exit(EXIT_FAILURE);
        }

        lseek(fd, files[i].offset, SEEK_SET);
        ssize_t bytesRead = read(fd, buffer, files[i].size);

        if (bytesRead < 0) {
            perror("Failed to read the file data from disk");
            free(buffer);
            close(fd);
            continue;
        }

        FILE *recoveredFile = fopen(files[i].filename, "wb");
        if (recoveredFile == NULL) {
            perror("Failed to open the file for writing");
            free(buffer);
            close(fd);
            continue;
        }

        fwrite(buffer, 1, bytesRead, recoveredFile);
        fclose(recoveredFile);
        free(buffer);
        close(fd);
        printf("Recovered %s with size %lu bytes\n", files[i].filename, files[i].size);
    }
}

void printUsage(const char *programName) {
    printf("Usage: %s <disk_image>\n", programName);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    RecoverableFile files[MAX_FILES];
    int fileCount = 0;

    scanDiskForFiles(argv[1], files, &fileCount);
    recoverFiles(argv[1], files, fileCount);

    return EXIT_SUCCESS;
}
//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define FILE_NAME_LENGTH 256

typedef struct {
    char name[FILE_NAME_LENGTH];
    long offset;
    size_t size;
} FileEntry;

FileEntry fileList[MAX_FILES];
int fileCount = 0;

void addFileEntry(const char* name, long offset, size_t size) {
    if (fileCount < MAX_FILES) {
        strncpy(fileList[fileCount].name, name, FILE_NAME_LENGTH);
        fileList[fileCount].offset = offset;
        fileList[fileCount].size = size;
        fileCount++;
    } else {
        fprintf(stderr, "Maximum file limit reached.\n");
    }
}

void recoverFile(int disk_fd, const FileEntry* file) {
    char* buffer = malloc(file->size);
    if (!buffer) {
        perror("Memory allocation error");
        return;
    }
    
    lseek(disk_fd, file->offset, SEEK_SET);
    ssize_t bytesRead = read(disk_fd, buffer, file->size);
    
    if (bytesRead < 0) {
        perror("Error reading file");
        free(buffer);
        return;
    } else if (bytesRead < file->size) {
        printf("Warning: Only read %ld bytes of %s, expected %zu bytes.\n", bytesRead, file->name, file->size);
    }
    
    FILE* outFile = fopen(file->name, "wb");
    if (!outFile) {
        perror("Error creating output file");
        free(buffer);
        return;
    }
    
    fwrite(buffer, 1, bytesRead, outFile);
    fclose(outFile);
    
    printf("Recovered file: %s (%zu bytes)\n", file->name, bytesRead);
    free(buffer);
}

void printFileList() {
    printf("Files available for recovery:\n");
    for (int i = 0; i < fileCount; i++) {
        printf("%d: %s (Offset: %ld, Size: %zu bytes)\n", i+1, fileList[i].name, fileList[i].offset, fileList[i].size);
    }
}

void displayUsage(const char* programName) {
    fprintf(stderr, "Usage: %s <disk_image_file>\n", programName);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        displayUsage(argv[0]);
        return EXIT_FAILURE;
    }

    const char* diskImage = argv[1];
    int disk_fd = open(diskImage, O_RDONLY);
    if (disk_fd < 0) {
        perror("Failed to open disk image");
        return EXIT_FAILURE;
    }

    // Simulated entries for the sake of example
    addFileEntry("recovered_file1.txt", 1024, 2048);
    addFileEntry("recovered_file2.txt", 4096, 3072);
    addFileEntry("recovered_file3.txt", 8192, 512);
    
    printFileList();
    
    printf("Recovering files...\n");
    for (int i = 0; i < fileCount; i++) {
        recoverFile(disk_fd, &fileList[i]);
    }
    
    close(disk_fd);
    return EXIT_SUCCESS;
}
//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LENGTH 256
#define MAX_FILES 100

typedef struct {
    char fileName[MAX_METADATA_LENGTH];
    long fileSize; // in bytes
    char creationDate[MAX_METADATA_LENGTH];
    char lastModified[MAX_METADATA_LENGTH];
    char fileType[MAX_METADATA_LENGTH];
} MetaData;

MetaData fileMetadata[MAX_FILES];
int fileCount = 0;

void clearMetadata() {
    for (int i = 0; i < MAX_FILES; i++) {
        strcpy(fileMetadata[i].fileName, "");
        fileMetadata[i].fileSize = 0;
        strcpy(fileMetadata[i].creationDate, "");
        strcpy(fileMetadata[i].lastModified, "");
        strcpy(fileMetadata[i].fileType, "");
    }
    fileCount = 0;
}

void extractMetadata(const char* filePath) {
    FILE *file = fopen(filePath, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Simulating metadata extraction
    strcpy(fileMetadata[fileCount].fileName, filePath);
    fseek(file, 0, SEEK_END);
    fileMetadata[fileCount].fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    strcpy(fileMetadata[fileCount].creationDate, "2023-01-01"); // Placeholder
    strcpy(fileMetadata[fileCount].lastModified, "2023-01-10"); // Placeholder
    strcpy(fileMetadata[fileCount].fileType, "text/plain"); // Example type

    fclose(file);
    fileCount++;
}

void displayMetadata() {
    printf("Extracted Metadata:\n\n");
    for (int i = 0; i < fileCount; i++) {
        printf("File Name: %s\n", fileMetadata[i].fileName);
        printf("File Size: %ld bytes\n", fileMetadata[i].fileSize);
        printf("Creation Date: %s\n", fileMetadata[i].creationDate);
        printf("Last Modified: %s\n", fileMetadata[i].lastModified);
        printf("File Type: %s\n\n", fileMetadata[i].fileType);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ...\n", argv[0]);
        return 1;
    }

    clearMetadata();

    for (int i = 1; i < argc; i++) {
        printf("Extracting metadata for: %s\n", argv[i]);
        extractMetadata(argv[i]);
    }

    displayMetadata();

    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A structure to hold metadata of a file
typedef struct {
    char title[255];
    char author[100];
    char creationDate[30];
    char lastModified[30];
    int fileSize;
} FileMetadata;

// Function prototypes
FileMetadata extractMetadata(const char *filename);
void printMetadata(const FileMetadata *metadata);
void inputFilename(char *filename, size_t size);

int main() {
    char filename[255];
    FileMetadata metadata;

    printf("Elementary, my dear Watson! Please provide the path to the file to inspect: ");
    inputFilename(filename, sizeof(filename));

    metadata = extractMetadata(filename);
    printMetadata(&metadata);

    return 0;
}

void inputFilename(char *filename, size_t size) {
    if (fgets(filename, size, stdin) != NULL) {
        filename[strcspn(filename, "\n")] = 0;  // Remove trailing newline
    } else {
        fprintf(stderr, "Error reading filename.\n");
        exit(EXIT_FAILURE);
    }
}

FileMetadata extractMetadata(const char *filename) {
    FileMetadata metadata;
    FILE *file = fopen(filename, "rb");

    if (!file) {
        fprintf(stderr, "Drat! The file could not be opened: %s\n", filename);
        strcpy(metadata.title, "Unknown");
        strcpy(metadata.author, "Unknown");
        strcpy(metadata.creationDate, "Unknown");
        strcpy(metadata.lastModified, "Unknown");
        metadata.fileSize = 0;
        return metadata;
    }

    // Simulating metadata extraction
    snprintf(metadata.title, sizeof(metadata.title), "Title of %s", filename);
    snprintf(metadata.author, sizeof(metadata.author), "Sir Arthur Conan Doyle");
    snprintf(metadata.creationDate, sizeof(metadata.creationDate), "2023-10-01");
    snprintf(metadata.lastModified, sizeof(metadata.lastModified), "2023-10-02");

    fseek(file, 0, SEEK_END);
    metadata.fileSize = ftell(file);
    fclose(file);

    return metadata;
}

void printMetadata(const FileMetadata *metadata) {
    printf("\n--- Metadata Extracted ---\n");
    printf("Title: %s\n", metadata->title);
    printf("Author: %s\n", metadata->author);
    printf("Creation Date: %s\n", metadata->creationDate);
    printf("Last Modified: %s\n", metadata->lastModified);
    printf("File Size: %d bytes\n", metadata->fileSize);
    printf("---------------------------\n");
}
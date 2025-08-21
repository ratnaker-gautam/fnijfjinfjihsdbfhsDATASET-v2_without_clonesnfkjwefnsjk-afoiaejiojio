//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FORMATS 50
#define MAX_METADATA_LENGTH 256

typedef struct {
    char format[MAX_METADATA_LENGTH];
    char artist[MAX_METADATA_LENGTH];
    char title[MAX_METADATA_LENGTH];
    char album[MAX_METADATA_LENGTH];
    int year;
} Metadata;

typedef struct {
    char filename[MAX_METADATA_LENGTH];
    Metadata metadata;
} FileMetadata;

// Function declarations
void extractMetadata(FileMetadata *fileMeta);
void printMetadata(const FileMetadata *fileMeta);
void readFiles(FileMetadata *fileMetas, int *count);
void printAllMetadata(const FileMetadata *fileMetas, int count);
void clearNewline(char *str);

int main() {
    FileMetadata fileMetas[MAX_FILES];
    int fileCount = 0;

    readFiles(fileMetas, &fileCount);
    printAllMetadata(fileMetas, fileCount);

    return 0;
}

// Function to extract metadata from a file
void extractMetadata(FileMetadata *fileMeta) {
    // Simulated metadata extraction for demonstration purposes
    strcpy(fileMeta->metadata.format, "MP3");
    strcpy(fileMeta->metadata.artist, "The Artist");
    strcpy(fileMeta->metadata.title, "The Title");
    strcpy(fileMeta->metadata.album, "The Album");
    fileMeta->metadata.year = 2023;
}

// Function to print the metadata of a single file
void printMetadata(const FileMetadata *fileMeta) {
    printf("\nFile: %s\n", fileMeta->filename);
    printf("Format: %s\n", fileMeta->metadata.format);
    printf("Artist: %s\n", fileMeta->metadata.artist);
    printf("Title: %s\n", fileMeta->metadata.title);
    printf("Album: %s\n", fileMeta->metadata.album);
    printf("Year: %d\n", fileMeta->metadata.year);
}

// Function to read file names from user input
void readFiles(FileMetadata *fileMetas, int *count) {
    char input[MAX_METADATA_LENGTH];
    
    printf("Enter number of files to process: ");
    fgets(input, sizeof(input), stdin);
    clearNewline(input);
    *count = atoi(input);

    for (int i = 0; i < *count; i++) {
        printf("Enter the filename for file %d: ", i + 1);
        fgets(fileMetas[i].filename, sizeof(fileMetas[i].filename), stdin);
        clearNewline(fileMetas[i].filename);

        extractMetadata(&fileMetas[i]);
    }
}

// Function to print all metadata of the files
void printAllMetadata(const FileMetadata *fileMetas, int count) {
    printf("\nMetadata Information:\n");
    for (int i = 0; i < count; i++) {
        printMetadata(&fileMetas[i]);
    }
}

// Helper function to remove newline character from string
void clearNewline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}
//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold metadata information
typedef struct {
    char filename[256];
    size_t size;
    char creation_date[20];
    char modification_date[20];
    char type[30];
} FileMetaData;

// Function to get the file size
size_t getFileSize(FILE *file) {
    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fseek(file, 0, SEEK_SET); // Reset the file pointer to the beginning
    return size;
}

// Function to simulate metadata extraction
void extractMetadata(const char *filePath, FileMetaData *metaData) {
    FILE *file = fopen(filePath, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    // Fill in the metadata structure
    strncpy(metaData->filename, filePath, sizeof(metaData->filename));
    metaData->size = getFileSize(file);
    strncpy(metaData->creation_date, "2023-10-01", sizeof(metaData->creation_date)); // Simulated data
    strncpy(metaData->modification_date, "2023-10-05", sizeof(metaData->modification_date)); // Simulated data
    strncpy(metaData->type, "Unknown", sizeof(metaData->type)); // Simulated data, depends on file content

    fclose(file);
}

// Function to display metadata
void displayMetadata(const FileMetaData *metaData) {
    printf("---- Metadata Information ----\n");
    printf("Filename: %s\n", metaData->filename);
    printf("Size: %zu bytes\n", metaData->size);
    printf("Creation Date: %s\n", metaData->creation_date);
    printf("Modification Date: %s\n", metaData->modification_date);
    printf("File Type: %s\n", metaData->type);
    printf("------------------------------\n");
}

// Function to list files in a directory
void listFilesInDirectory(const char *dirName) {
    // Note: only works with Linux systems.
    char command[300];
    snprintf(command, sizeof(command), "ls \"%s\"", dirName);
    printf("Files in directory '%s':\n", dirName);
    system(command);
}

// Main function
int main() {
    char dirPath[256];
    printf("Enter the directory path to list files: ");
    fgets(dirPath, sizeof(dirPath), stdin);
    dirPath[strcspn(dirPath, "\n")] = 0; // Remove new line character

    listFilesInDirectory(dirPath);

    char filePath[256];
    printf("Enter the file path to extract metadata: ");
    fgets(filePath, sizeof(filePath), stdin);
    filePath[strcspn(filePath, "\n")] = 0; // Remove new line character

    FileMetaData metaData;
    extractMetadata(filePath, &metaData);
    displayMetadata(&metaData);

    return 0;
}
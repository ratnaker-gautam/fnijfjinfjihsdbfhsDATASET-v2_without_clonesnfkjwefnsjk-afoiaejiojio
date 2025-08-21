//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA 100
#define MAX_LENGTH 256

typedef struct {
    char key[MAX_LENGTH];
    char value[MAX_LENGTH];
} Metadata;

typedef struct {
    char filename[MAX_LENGTH];
    Metadata metadata[MAX_METADATA];
    int count;
} FileMetadata;

void initializeMetadata(FileMetadata *fileMeta, const char *filename) {
    strncpy(fileMeta->filename, filename, MAX_LENGTH);
    fileMeta->count = 0;
}

void addMetadata(FileMetadata *fileMeta, const char *key, const char *value) {
    if (fileMeta->count < MAX_METADATA) {
        strncpy(fileMeta->metadata[fileMeta->count].key, key, MAX_LENGTH);
        strncpy(fileMeta->metadata[fileMeta->count].value, value, MAX_LENGTH);
        fileMeta->count++;
    } else {
        printf("Maximum metadata limit reached for file: %s\n", fileMeta->filename);
    }
}

void printMetadata(const FileMetadata *fileMeta) {
    printf("Metadata for file: %s\n", fileMeta->filename);
    for (int i = 0; i < fileMeta->count; i++) {
        printf("Key: %s, Value: %s\n", fileMeta->metadata[i].key, fileMeta->metadata[i].value);
    }
}

void saveMetadataToFile(const FileMetadata *fileMeta) {
    FILE *file = fopen("metadata_output.txt", "w");
    if (file == NULL) {
        perror("Unable to open output file");
        return;
    }
    for (int i = 0; i < fileMeta->count; i++) {
        fprintf(file, "%s: %s\n", fileMeta->metadata[i].key, fileMeta->metadata[i].value);
    }
    fclose(file);
    printf("Metadata saved to metadata_output.txt\n");
}

void loadMetadataFromFile(FileMetadata *fileMeta) {
    FILE *file = fopen(fileMeta->filename, "r");
    if (file == NULL) {
        perror("Unable to open input file");
        return;
    }
    
    char line[MAX_LENGTH * 2];
    while (fgets(line, sizeof(line), file) != NULL) {
        char *key = strtok(line, ":");
        char *value = strtok(NULL, "\n");
        if (key && value) {
            addMetadata(fileMeta, key, value);
        }
    }
    fclose(file);
    printf("Loaded metadata from %s\n", fileMeta->filename);
}

int main() {
    FileMetadata myFile;
    const char *inputFileName = "input.txt";
    
    // Initialize metadata structure
    initializeMetadata(&myFile, inputFileName);
    
    // Load metadata from an input file
    loadMetadataFromFile(&myFile);
    
    // Print loaded metadata
    printMetadata(&myFile);
    
    // Add some additional metadata
    addMetadata(&myFile, "Author", "John Doe");
    addMetadata(&myFile, "Version", "1.0");
    
    // Print updated metadata
    printMetadata(&myFile);
    
    // Save all metadata to output file
    saveMetadataToFile(&myFile);
    
    return 0;
}
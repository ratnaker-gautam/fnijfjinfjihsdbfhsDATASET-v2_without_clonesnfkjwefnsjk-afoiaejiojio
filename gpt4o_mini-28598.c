//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LENGTH 1024
#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 768

typedef struct Metadata {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

typedef struct MetadataExtractor {
    Metadata *metadata;
    int count;
    int capacity;
} MetadataExtractor;

// Function to initialize the MetadataExtractor
void initMetadataExtractor(MetadataExtractor *extractor, int capacity) {
    extractor->metadata = (Metadata *)malloc(capacity * sizeof(Metadata));
    extractor->count = 0;
    extractor->capacity = capacity;
}

// Function to add metadata
void addMetadata(MetadataExtractor *extractor, const char *key, const char *value) {
    if (extractor->count >= extractor->capacity) {
        extractor->capacity *= 2;
        extractor->metadata = (Metadata *)realloc(extractor->metadata, 
                                                   extractor->capacity * sizeof(Metadata));
    }
    strcpy(extractor->metadata[extractor->count].key, key);
    strcpy(extractor->metadata[extractor->count].value, value);
    extractor->count++;
}

// Function to display all metadata
void displayMetadata(const MetadataExtractor *extractor) {
    printf("Metadata Extracted:\n");
    for (int i = 0; i < extractor->count; i++) {
        printf("%s: %s\n", extractor->metadata[i].key, extractor->metadata[i].value);
    }
}

// Function to free the MetadataExtractor resources
void freeMetadataExtractor(MetadataExtractor *extractor) {
    free(extractor->metadata);
    extractor->count = 0;
    extractor->capacity = 0;
}

// Function to extract metadata from a sample text
void extractMetadataFromText(MetadataExtractor *extractor, const char *text) {
    char *line = strtok(strdup(text), "\n");
    while (line) {
        char *colon = strchr(line, ':');
        if (colon) {
            *colon = '\0'; // terminate key string
            char *key = line;
            char *value = colon + 1; // the value starts after the colon

            // Trim leading spaces from value
            while (*value == ' ') {
                value++;
            }

            addMetadata(extractor, key, value);
        }
        line = strtok(NULL, "\n");
    }
}

int main() {
    // Sample text containing metadata
    const char *sampleText = "Title: Example Metadata Extractor\n"
                             "Author: John Doe\n"
                             "Version: 1.0.0\n"
                             "License: MIT\n"
                             "Description: This tool extracts metadata from text.\n";
    
    MetadataExtractor extractor;
    
    // Initialize the MetadataExtractor
    initMetadataExtractor(&extractor, 5);

    // Extract metadata
    extractMetadataFromText(&extractor, sampleText);

    // Display extracted metadata
    displayMetadata(&extractor);

    // Free allocated resources
    freeMetadataExtractor(&extractor);

    return 0;
}
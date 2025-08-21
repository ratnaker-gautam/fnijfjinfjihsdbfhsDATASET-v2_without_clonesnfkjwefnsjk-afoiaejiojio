//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

typedef struct {
    Metadata metadata[MAX_METADATA];
    int count;
} MetadataExtractor;

// Function to initialize the MetadataExtractor
void initExtractor(MetadataExtractor *extractor) {
    extractor->count = 0;
}

// Function to add metadata
void addMetadata(MetadataExtractor *extractor, const char *name, const char *value) {
    if (extractor->count < MAX_METADATA) {
        strncpy(extractor->metadata[extractor->count].name, name, MAX_NAME_LENGTH - 1);
        strncpy(extractor->metadata[extractor->count].value, value, MAX_VALUE_LENGTH - 1);
        extractor->count++;
    } else {
        printf("Metadata list is full! Cannot add more metadata.\n");
    }
}

// Function to retrieve metadata by name
const char* getMetadataValue(MetadataExtractor *extractor, const char *name) {
    for (int i = 0; i < extractor->count; i++) {
        if (strcmp(extractor->metadata[i].name, name) == 0) {
            return extractor->metadata[i].value;
        }
    }
    return NULL; // Not found
}

// Function to print all metadata
void printAllMetadata(MetadataExtractor *extractor) {
    printf("Metadata List:\n");
    for (int i = 0; i < extractor->count; i++) {
        printf("Name: %s, Value: %s\n", extractor->metadata[i].name, extractor->metadata[i].value);
    }
}

// Function to sort metadata alphabetically by name
void sortMetadata(MetadataExtractor *extractor) {
    for (int i = 0; i < extractor->count - 1; i++) {
        for (int j = i + 1; j < extractor->count; j++) {
            if (strcmp(extractor->metadata[i].name, extractor->metadata[j].name) > 0) {
                Metadata temp = extractor->metadata[i];
                extractor->metadata[i] = extractor->metadata[j];
                extractor->metadata[j] = temp;
            }
        }
    }
}

// Function to count occurrences of a specific value in the metadata
int countValueOccurrences(MetadataExtractor *extractor, const char *value) {
    int count = 0;
    for (int i = 0; i < extractor->count; i++) {
        if (strcmp(extractor->metadata[i].value, value) == 0) {
            count++;
        }
    }
    return count;
}

int main() {
    MetadataExtractor extractor;
    initExtractor(&extractor);
    
    // Adding some sample metadata
    addMetadata(&extractor, "Author", "Alice");
    addMetadata(&extractor, "Version", "1.0");
    addMetadata(&extractor, "Date", "2023-10-01");
    addMetadata(&extractor, "Description", "A program to extract metadata");
    addMetadata(&extractor, "Author", "Bob"); // Same key to test duplicate handling
    addMetadata(&extractor, "License", "MIT");
    
    // Print all metadata
    printAllMetadata(&extractor);
    
    // Retrieve specific metadata value
    const char *authorValue = getMetadataValue(&extractor, "Author");
    if (authorValue) {
        printf("The first author listed is: %s\n", authorValue);
    } else {
        printf("Author not found.\n");
    }

    // Sort and print sorted metadata
    sortMetadata(&extractor);
    printf("\nSorted Metadata List:\n");
    printAllMetadata(&extractor);
    
    // Count occurrences of "Alice"
    int aliceCount = countValueOccurrences(&extractor, "Alice");
    printf("\nThe value 'Alice' appears %d time(s) in the metadata.\n", aliceCount);

    return 0;
}
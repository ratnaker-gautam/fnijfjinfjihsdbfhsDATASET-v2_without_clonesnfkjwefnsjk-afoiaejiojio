//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

// Structure to hold metadata
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

// Function to parse metadata from a string
int parseMetadata(const char *metadataStr, Metadata *metadataArr) {
    int count = 0;
    char *token;
    char strCopy[256];
    strncpy(strCopy, metadataStr, sizeof(strCopy));
    strCopy[sizeof(strCopy) - 1] = '\0';  // Ensure null-termination

    // Split by semicolon
    token = strtok(strCopy, ";");
    while (token != NULL && count < MAX_METADATA) {
        char *delimiter = strchr(token, '=');
        if (delimiter != NULL) {
            *delimiter = '\0'; // Split into key and value
            strncpy(metadataArr[count].key, token, MAX_KEY_LENGTH);
            strncpy(metadataArr[count].value, delimiter + 1, MAX_VALUE_LENGTH);
            count++;
        }
        token = strtok(NULL, ";");
    }
    
    return count;
}

// Function to print metadata
void printMetadata(const Metadata *metadataArr, int count) {
    printf("Parsed Metadata:\n");
    for (int i = 0; i < count; i++) {
        printf("Key: %s, Value: %s\n", metadataArr[i].key, metadataArr[i].value);
    }
}

// Function to save metadata to a file
void saveMetadataToFile(const Metadata *metadataArr, int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file != NULL) {
        for (int i = 0; i < count; i++) {
            fprintf(file, "%s=%s\n", metadataArr[i].key, metadataArr[i].value);
        }
        fclose(file);
        printf("Metadata saved to %s\n", filename);
    } else {
        perror("Could not open file for writing");
    }
}

// Main functionality
int main() {
    Metadata metadataArr[MAX_METADATA];
    char inputMetadata[256];
    
    printf("Enter metadata (format: key1=value1;key2=value2;...): ");
    fgets(inputMetadata, sizeof(inputMetadata), stdin);
    inputMetadata[strcspn(inputMetadata, "\n")] = 0; // Remove newline

    int metadataCount = parseMetadata(inputMetadata, metadataArr);
    printMetadata(metadataArr, metadataCount);
    
    const char *outputFilename = "metadata.txt";
    saveMetadataToFile(metadataArr, metadataCount, outputFilename);
    
    return EXIT_SUCCESS;
}
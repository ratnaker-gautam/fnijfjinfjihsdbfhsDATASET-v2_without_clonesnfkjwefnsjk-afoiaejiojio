//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

// Struct to hold key-value pairs
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValue;

// Function to extract metadata from a string
void extractMetadata(char* input, KeyValue* metadata) {
    char* line = strtok(input, "\n");
    while (line!= NULL) {
        char* key = strtok(line, ": ");
        char* value = strtok(NULL, "\n");
        if (key!= NULL && value!= NULL) {
            strncpy(metadata->key, key, MAX_KEY_LENGTH);
            strncpy(metadata->value, value, MAX_VALUE_LENGTH);
            break;
        }
        line = strtok(NULL, "\n");
    }
}

// Function to print metadata
void printMetadata(KeyValue* metadata) {
    printf("Key: %s\nValue: %s\n", metadata->key, metadata->value);
}

// Main function
int main() {
    // Sample input string
    char* input = "Title: The Catcher in the Rye\nAuthor: J.D. Salinger\nYear: 1951";

    // Initialize metadata struct
    KeyValue metadata;
    memset(&metadata, 0, sizeof(KeyValue));

    // Extract metadata from input string
    extractMetadata(input, &metadata);

    // Print extracted metadata
    printf("Metadata:\n");
    printMetadata(&metadata);

    return 0;
}
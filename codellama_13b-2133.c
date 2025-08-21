//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: detailed
/*
 * C Metadata Extractor Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_METADATA_SIZE 1024

typedef struct {
    char name[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
} Metadata;

void extract_metadata(char *input, Metadata *metadata) {
    // Split the input string into an array of strings using the ":" delimiter
    char *tokens[MAX_METADATA_SIZE];
    char *token = strtok(input, ":");
    int i = 0;
    while (token != NULL && i < MAX_METADATA_SIZE) {
        tokens[i++] = token;
        token = strtok(NULL, ":");
    }

    // Copy the metadata to the output array
    for (int i = 0; i < MAX_METADATA_SIZE; i++) {
        if (tokens[i] != NULL) {
            strcpy(metadata[i].name, tokens[i]);
            strcpy(metadata[i].value, tokens[i + 1]);
            i++;
        }
    }
}

int main() {
    // Example input string
    char input[] = "name:John Doe:age:30:gender:male";

    // Declare an array of Metadata structures to store the extracted metadata
    Metadata metadata[MAX_METADATA_SIZE];

    // Extract the metadata
    extract_metadata(input, metadata);

    // Print the extracted metadata
    for (int i = 0; i < MAX_METADATA_SIZE; i++) {
        if (metadata[i].name[0] != '\0') {
            printf("%s: %s\n", metadata[i].name, metadata[i].value);
        }
    }

    return 0;
}
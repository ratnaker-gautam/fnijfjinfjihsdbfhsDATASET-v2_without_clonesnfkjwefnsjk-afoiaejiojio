//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 128

// Struct to hold metadata key-value pairs
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

// Function to split a line of text into key-value pairs
void split_line(char *line, Metadata *metadata) {
    char *key = NULL;
    char *value = NULL;
    char *token = strtok(line, ":");

    if (token == NULL) {
        return;
    }

    // Check if key is already set
    if (metadata->key[0]!= '\0') {
        printf("Error: Duplicate key found.\n");
        return;
    }

    // Copy key (up to MAX_KEY_LENGTH characters)
    strncpy(metadata->key, token, MAX_KEY_LENGTH);
    metadata->key[MAX_KEY_LENGTH - 1] = '\0';

    // Check if value is present
    if ((value = strtok(NULL, ":")) == NULL) {
        printf("Error: Missing value for key '%s'.\n", metadata->key);
        return;
    }

    // Copy value (up to MAX_VALUE_LENGTH characters)
    strncpy(metadata->value, value, MAX_VALUE_LENGTH);
    metadata->value[MAX_VALUE_LENGTH - 1] = '\0';
}

// Function to print metadata in a human-readable format
void print_metadata(Metadata *metadata) {
    printf("Key: %s\n", metadata->key);
    printf("Value: %s\n\n", metadata->value);
}

// Main function to read input file and extract metadata
int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    Metadata metadata;

    // Check if input file was provided
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Open input file for reading
    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read each line of input file
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        // Split line into key-value pairs
        split_line(line, &metadata);

        // Print extracted metadata
        print_metadata(&metadata);
    }

    // Close input file
    fclose(input_file);

    return 0;
}
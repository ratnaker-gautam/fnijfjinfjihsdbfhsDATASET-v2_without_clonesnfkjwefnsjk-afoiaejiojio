//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 200

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char delimiter = '=';
    int num_metadata = 0;
    Metadata *metadata = NULL;

    // Open the input file
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read the metadata from the input file
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        // Check if the line contains metadata
        if (strchr(line, delimiter)!= NULL) {
            num_metadata++;
        }
    }

    // Allocate memory for the metadata array
    metadata = (Metadata *) malloc(num_metadata * sizeof(Metadata));
    if (metadata == NULL) {
        printf("Error: Could not allocate memory for metadata.\n");
        exit(1);
    }

    // Read the metadata from the input file again
    rewind(input_file);
    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        // Check if the line contains metadata
        if (strchr(line, delimiter)!= NULL) {
            // Extract the key and value from the line
            char *key_start = strtok(line, "=");
            char *value_start = strtok(NULL, "\r\n");

            // Copy the key and value into the metadata struct
            strncpy(metadata[i].key, key_start, MAX_KEY_LENGTH);
            strncpy(metadata[i].value, value_start, MAX_VALUE_LENGTH);

            // Increment the metadata counter
            i++;
        }
    }

    // Print the metadata
    for (i = 0; i < num_metadata; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    // Free the memory allocated for the metadata array
    free(metadata);

    // Close the input file
    fclose(input_file);

    return 0;
}
//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

// Struct to hold metadata
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

// Function to split a line into a key-value pair
void parse_line(char* line, Metadata* metadata) {
    char* key_start = line;
    char* value_start = strchr(line, ':');
    if (value_start == NULL) {
        printf("Invalid line: %s\n", line);
        return;
    }
    *value_start = '\0';
    strncpy(metadata->key, key_start, MAX_KEY_LENGTH);
    strncpy(metadata->value, value_start + 1, MAX_VALUE_LENGTH);
}

// Function to read metadata from a file
void read_metadata(FILE* file, Metadata* metadata) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parse_line(line, metadata);
    }
}

// Function to write metadata to a file
void write_metadata(FILE* file, Metadata* metadata) {
    fprintf(file, "Key: %s\nValue: %s\n", metadata->key, metadata->value);
}

// Function to extract metadata from a file
int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    Metadata metadata;
    read_metadata(input_file, &metadata);

    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        return 1;
    }

    write_metadata(output_file, &metadata);
    fclose(output_file);

    fclose(input_file);
    return 0;
}
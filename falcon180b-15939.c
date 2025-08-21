//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 200

// Function prototypes
void parse_line(char *line, char **key, char **value);
int compare_keys(const void *a, const void *b);
void print_metadata(FILE *output, char *key, char *value);

// Main function
int main(int argc, char *argv[]) {
    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output = fopen("metadata.txt", "w");
    if (output == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input)!= NULL) {
        char *key = NULL;
        char *value = NULL;
        parse_line(line, &key, &value);

        if (key!= NULL && value!= NULL) {
            print_metadata(output, key, value);
        }

        free(key);
        free(value);
    }

    fclose(input);
    fclose(output);

    return 0;
}

// Function to parse a line of text and extract key-value pairs
void parse_line(char *line, char **key, char **value) {
    *key = NULL;
    *value = NULL;

    char *token = strtok(line, ": ");
    if (token!= NULL) {
        *key = strdup(token);
    }

    token = strtok(NULL, ": ");
    if (token!= NULL) {
        *value = strdup(token);
    }
}

// Function to compare two keys for sorting
int compare_keys(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

// Function to print a key-value pair to the output file
void print_metadata(FILE *output, char *key, char *value) {
    fprintf(output, "%s: %s\n", key, value);
}
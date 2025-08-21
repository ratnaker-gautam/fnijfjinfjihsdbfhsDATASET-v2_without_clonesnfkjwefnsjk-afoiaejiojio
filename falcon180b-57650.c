//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

void read_file(FILE *file, Metadata *metadata) {
    char line[MAX_LINE_LENGTH];
    char *key, *value;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line[strcspn(line, "\r\n")] = '\0'; // remove newline character

        key = strtok(line, ":");
        if (key == NULL) {
            continue;
        }

        value = strtok(NULL, ":");
        if (value == NULL) {
            continue;
        }

        strcpy(metadata->key, key);
        strcpy(metadata->value, value);
    }
}

void write_file(FILE *file, Metadata *metadata) {
    fprintf(file, "Key: %s\nValue: %s\n", metadata->key, metadata->value);
}

int main() {
    FILE *input_file, *output_file;
    Metadata metadata;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    read_file(input_file, &metadata);
    write_file(output_file, &metadata);

    fclose(input_file);
    fclose(output_file);

    return 0;
}
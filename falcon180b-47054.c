//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_KEY_LENGTH 20
#define MAX_VALUE_LENGTH 40

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

void read_metadata(FILE *file, Metadata *metadata) {
    char line[MAX_LINE_LENGTH];
    char delimiter = ':';

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *key = strtok(line, &delimiter);
        char *value = strtok(NULL, &delimiter);

        strncpy(metadata->key, key, MAX_KEY_LENGTH);
        strncpy(metadata->value, value, MAX_VALUE_LENGTH);
    }
}

void print_metadata(Metadata *metadata) {
    printf("Key: %s\nValue: %s\n", metadata->key, metadata->value);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    Metadata metadata;

    while (fgets(metadata.key, MAX_KEY_LENGTH, input_file)!= NULL) {
        fgets(metadata.value, MAX_VALUE_LENGTH, input_file);
        print_metadata(&metadata);
        fprintf(output_file, "%s:%s\n", metadata.key, metadata.value);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}
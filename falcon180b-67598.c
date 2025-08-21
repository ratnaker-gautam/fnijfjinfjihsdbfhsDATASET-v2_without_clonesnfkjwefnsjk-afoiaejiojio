//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEY_SIZE 64
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Metadata;

void read_metadata(FILE *fp, Metadata *metadata) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        char *key = strtok(line, ": ");
        if (key == NULL) {
            continue;
        }
        char *value = strtok(NULL, ": ");
        if (value == NULL) {
            continue;
        }
        strncpy(metadata->key, key, MAX_KEY_SIZE - 1);
        strncpy(metadata->value, value, MAX_VALUE_SIZE - 1);
        metadata->key[MAX_KEY_SIZE - 1] = '\0';
        metadata->value[MAX_VALUE_SIZE - 1] = '\0';
    }
}

void write_metadata(FILE *fp, Metadata metadata) {
    fprintf(fp, "Key: %s\nValue: %s\n", metadata.key, metadata.value);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_fp = fopen(argv[1], "r");
    if (input_fp == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_fp = fopen(argv[2], "w");
    if (output_fp == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_fp);
        return 1;
    }

    Metadata metadata;
    read_metadata(input_fp, &metadata);

    write_metadata(output_fp, metadata);

    fclose(input_fp);
    fclose(output_fp);

    return 0;
}
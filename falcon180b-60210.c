//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 64
#define MAX_TOKEN_LENGTH 64

// struct to hold metadata
typedef struct {
    char name[MAX_TOKEN_LENGTH];
    char value[MAX_TOKEN_LENGTH];
} metadata_t;

// function to extract metadata
void extract_metadata(char* line, metadata_t* meta) {
    char* token = strtok(line, ":");
    if (token == NULL) {
        return;
    }
    strcpy(meta->name, token);

    token = strtok(NULL, ":");
    if (token == NULL) {
        return;
    }
    strcpy(meta->value, token);
}

// function to print metadata
void print_metadata(metadata_t* meta) {
    printf("Name: %s\nValue: %s\n", meta->name, meta->value);
}

// function to read file and extract metadata
void read_file(FILE* fp, metadata_t* meta) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        extract_metadata(line, meta);
        print_metadata(meta);
    }
}

// main function
int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE* input_fp = fopen(argv[1], "r");
    if (input_fp == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE* output_fp = fopen(argv[2], "w");
    if (output_fp == NULL) {
        printf("Error opening output file.\n");
        fclose(input_fp);
        return 1;
    }

    metadata_t meta;
    read_file(input_fp, &meta);

    fprintf(output_fp, "Name: %s\n", meta.name);
    fprintf(output_fp, "Value: %s\n", meta.value);

    fclose(input_fp);
    fclose(output_fp);

    return 0;
}
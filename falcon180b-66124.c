//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

// Struct to hold metadata
typedef struct {
    char *filename;
    int lines;
    int words;
    int chars;
} Metadata;

// Function to extract metadata from a file
void extract_metadata(const char *filename, Metadata *metadata) {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token;
    int lines = 0, words = 0, chars = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        lines++;
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            words++;
            chars += strlen(token);
            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);

    metadata->filename = strdup(filename);
    metadata->lines = lines;
    metadata->words = words;
    metadata->chars = chars;
}

// Function to print metadata
void print_metadata(const Metadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Lines: %d\n", metadata->lines);
    printf("Words: %d\n", metadata->words);
    printf("Characters: %d\n", metadata->chars);
}

// Function to free metadata memory
void free_metadata(Metadata *metadata) {
    free(metadata->filename);
    free(metadata);
}

int main(int argc, char *argv[]) {
    Metadata metadata;

    if (argc!= 2) {
        printf("Usage: %s FILENAME\n", argv[0]);
        return 1;
    }

    extract_metadata(argv[1], &metadata);
    print_metadata(&metadata);
    free_metadata(&metadata);

    return 0;
}
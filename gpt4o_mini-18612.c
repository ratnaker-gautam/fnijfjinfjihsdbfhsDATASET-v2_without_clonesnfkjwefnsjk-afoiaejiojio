//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 256
#define MAX_METADATA 10

typedef struct {
    char key[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
} Metadata;

void parse_metadata(FILE *fp, Metadata *metadata, int *count) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), fp) && *count < MAX_METADATA) {
        char *delimiter = strchr(line, ':');
        if (delimiter != NULL) {
            *delimiter = '\0';
            strncpy(metadata[*count].key, line, MAX_LINE_LENGTH);
            strncpy(metadata[*count].value, delimiter + 1, MAX_LINE_LENGTH);
            metadata[*count].value[strcspn(metadata[*count].value, "\n")] = 0; // remove newline
            (*count)++;
        }
    }
}

void display_metadata(Metadata *metadata, int count) {
    printf("\n--- Extracted Metadata ---\n");
    for (int i = 0; i < count; i++) {
        printf("Key: %s, Value: %s\n", metadata[i].key, metadata[i].value);
    }
}

bool read_file(const char *filename, FILE **fp) {
    *fp = fopen(filename, "r");
    if (*fp == NULL) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        return false;
    }
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <metadata_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *file_pointer;
    if (!read_file(argv[1], &file_pointer)) {
        return EXIT_FAILURE;
    }

    Metadata metadata[MAX_METADATA];
    int count = 0;

    parse_metadata(file_pointer, metadata, &count);
    fclose(file_pointer);

    display_metadata(metadata, count);

    return EXIT_SUCCESS;
}
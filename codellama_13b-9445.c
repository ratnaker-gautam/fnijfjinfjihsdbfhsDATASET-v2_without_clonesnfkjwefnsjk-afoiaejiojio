//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: romantic
/*
 * Unique C Metadata Extractor Example Program in a Romantic Style
 *
 * This program demonstrates how to extract metadata from a C program using
 * a romantic style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define METADATA_HEADER_LENGTH 32

typedef struct {
    char name[32];
    char author[32];
    char description[256];
} Metadata;

void extract_metadata(char *program_name, Metadata *metadata) {
    FILE *fp;
    char line[256];
    int line_count = 0;

    fp = fopen(program_name, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Unable to open file %s\n", program_name);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line_count == 0) {
            strcpy(metadata->name, line);
        } else if (line_count == 1) {
            strcpy(metadata->author, line);
        } else if (line_count == 2) {
            strcpy(metadata->description, line);
        }
        line_count++;
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    Metadata metadata;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <program_name>\n", argv[0]);
        exit(1);
    }

    extract_metadata(argv[1], &metadata);
    printf("Name: %s\n", metadata.name);
    printf("Author: %s\n", metadata.author);
    printf("Description: %s\n", metadata.description);

    return 0;
}
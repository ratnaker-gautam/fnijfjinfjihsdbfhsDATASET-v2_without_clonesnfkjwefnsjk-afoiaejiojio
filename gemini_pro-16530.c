//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define METADATA_SIZE 1024

struct Metadata {
    char *title;
    char *author;
    char *description;
    char *keywords;
};

struct Metadata *extract_metadata(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char *buffer = malloc(METADATA_SIZE);
    if (buffer == NULL) {
        fclose(fp);
        return NULL;
    }

    struct Metadata *metadata = malloc(sizeof(struct Metadata));
    if (metadata == NULL) {
        free(buffer);
        fclose(fp);
        return NULL;
    }

    metadata->title = NULL;
    metadata->author = NULL;
    metadata->description = NULL;
    metadata->keywords = NULL;

    while (fgets(buffer, METADATA_SIZE, fp) != NULL) {
        if (strncmp(buffer, "Title:", 6) == 0) {
            metadata->title = strdup(buffer + 6);
        } else if (strncmp(buffer, "Author:", 7) == 0) {
            metadata->author = strdup(buffer + 7);
        } else if (strncmp(buffer, "Description:", 11) == 0) {
            metadata->description = strdup(buffer + 11);
        } else if (strncmp(buffer, "Keywords:", 9) == 0) {
            metadata->keywords = strdup(buffer + 9);
        }
    }

    free(buffer);
    fclose(fp);

    return metadata;
}

void print_metadata(struct Metadata *metadata) {
    printf("Title: %s\n", metadata->title);
    printf("Author: %s\n", metadata->author);
    printf("Description: %s\n", metadata->description);
    printf("Keywords: %s\n", metadata->keywords);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    struct Metadata *metadata = extract_metadata(argv[1]);
    if (metadata == NULL) {
        printf("Error extracting metadata from file %s\n", argv[1]);
        return 1;
    }

    print_metadata(metadata);

    free(metadata->title);
    free(metadata->author);
    free(metadata->description);
    free(metadata->keywords);
    free(metadata);

    return 0;
}
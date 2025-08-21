//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 1024
#define MAX_LINE_LENGTH 256

typedef struct {
    char *title;
    char *author;
    char *date;
    char *keywords;
} Metadata;

void free_metadata(Metadata *metadata) {
    if (metadata) {
        free(metadata->title);
        free(metadata->author);
        free(metadata->date);
        free(metadata->keywords);
        free(metadata);
    }
}

Metadata *parse_metadata(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "[ERROR] Failed to open file: %s\n", filename);
        return NULL;
    }

    Metadata *metadata = malloc(sizeof(Metadata));
    if (!metadata) {
        fprintf(stderr, "[ERROR] Memory allocation failed for Metadata\n");
        fclose(file);
        return NULL;
    }
    metadata->title = NULL;
    metadata->author = NULL;
    metadata->date = NULL;
    metadata->keywords = NULL;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Title:")) {
            metadata->title = strdup(line + strlen("Title: "));
        } else if (strstr(line, "Author:")) {
            metadata->author = strdup(line + strlen("Author: "));
        } else if (strstr(line, "Date:")) {
            metadata->date = strdup(line + strlen("Date: "));
        } else if (strstr(line, "Keywords:")) {
            metadata->keywords = strdup(line + strlen("Keywords: "));
        }
    }

    fclose(file);
    return metadata;
}

void print_metadata(const Metadata *metadata) {
    if (metadata) {
        printf("Metadata extracted:\n");
        if (metadata->title) {
            printf("Title: %s", metadata->title);
        } else {
            printf("Title: [Not provided]\n");
        }
        if (metadata->author) {
            printf("Author: %s", metadata->author);
        } else {
            printf("Author: [Not provided]\n");
        }
        if (metadata->date) {
            printf("Date: %s", metadata->date);
        } else {
            printf("Date: [Not provided]\n");
        }
        if (metadata->keywords) {
            printf("Keywords: %s", metadata->keywords);
        } else {
            printf("Keywords: [Not provided]\n");
        }
    } else {
        fprintf(stderr, "[ERROR] No metadata to display\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "[ERROR] Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata *metadata = parse_metadata(argv[1]);
    if (!metadata) {
        fprintf(stderr, "[ERROR] Metadata extraction failed for file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    print_metadata(metadata);
    free_metadata(metadata);

    return EXIT_SUCCESS;
}
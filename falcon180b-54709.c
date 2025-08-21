//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

typedef struct {
    char *filename;
    char *author;
    char *title;
    char *date;
} Metadata;

Metadata *parse_metadata(FILE *file);

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    Metadata *metadata = parse_metadata(file);
    if (metadata == NULL) {
        printf("Error parsing metadata.\n");
        fclose(file);
        return 1;
    }

    printf("Filename: %s\n", metadata->filename);
    printf("Author: %s\n", metadata->author);
    printf("Title: %s\n", metadata->title);
    printf("Date: %s\n", metadata->date);

    free(metadata->filename);
    free(metadata->author);
    free(metadata->title);
    free(metadata->date);
    free(metadata);

    fclose(file);
    return 0;
}

Metadata *parse_metadata(FILE *file) {
    char line[MAX_LINE_LENGTH];
    Metadata *metadata = NULL;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (metadata == NULL) {
            if (strncmp(line, "filename:", 9) == 0) {
                char *filename = strdup(line + 9);
                metadata = (Metadata*) malloc(sizeof(Metadata));
                metadata->filename = filename;
            }
        } else if (strncmp(line, "author:", 7) == 0) {
            char *author = strdup(line + 7);
            metadata->author = author;
        } else if (strncmp(line, "title:", 6) == 0) {
            char *title = strdup(line + 6);
            metadata->title = title;
        } else if (strncmp(line, "date:", 5) == 0) {
            char *date = strdup(line + 5);
            metadata->date = date;
        }
    }

    if (metadata == NULL) {
        printf("Error parsing metadata.\n");
        return NULL;
    }

    return metadata;
}
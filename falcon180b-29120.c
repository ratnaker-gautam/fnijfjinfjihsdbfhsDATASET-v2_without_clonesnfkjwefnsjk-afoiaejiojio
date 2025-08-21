//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    char *author;
    char *title;
    char *date;
} Metadata;

void read_metadata(Metadata *metadata, FILE *file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strstr(line, "Author:")!= NULL) {
            char *author_start = strstr(line, "Author:") + strlen("Author:");
            metadata->author = strdup(author_start);
        } else if (strstr(line, "Title:")!= NULL) {
            char *title_start = strstr(line, "Title:") + strlen("Title:");
            metadata->title = strdup(title_start);
        } else if (strstr(line, "Date:")!= NULL) {
            char *date_start = strstr(line, "Date:") + strlen("Date:");
            metadata->date = strdup(date_start);
        }
    }
}

void print_metadata(Metadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Author: %s\n", metadata->author);
    printf("Title: %s\n", metadata->title);
    printf("Date: %s\n", metadata->date);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Metadata metadata;
    metadata.filename = argv[1];

    FILE *file = fopen(metadata.filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", metadata.filename);
        return 1;
    }

    read_metadata(&metadata, file);
    fclose(file);

    print_metadata(&metadata);

    return 0;
}
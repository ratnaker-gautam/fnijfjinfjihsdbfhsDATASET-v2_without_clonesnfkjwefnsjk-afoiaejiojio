//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

struct metadata {
    char *filename;
    int filesize;
    int linecount;
    char *author;
    char *title;
};

void extract_metadata(FILE *file, struct metadata *meta) {
    char line[MAX_LINE_LENGTH];
    char *filename = NULL;
    int filesize = 0;
    int linecount = 0;
    char *author = NULL;
    char *title = NULL;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "Filename:", 9) == 0) {
            filename = strdup(line + 9);
        } else if (strncmp(line, "File Size:", 11) == 0) {
            filesize = atoi(line + 11);
        } else if (strncmp(line, "Line Count:", 11) == 0) {
            linecount = atoi(line + 11);
        } else if (strncmp(line, "Author:", 7) == 0) {
            author = strdup(line + 7);
        } else if (strncmp(line, "Title:", 6) == 0) {
            title = strdup(line + 6);
        }
    }

    meta->filename = filename;
    meta->filesize = filesize;
    meta->linecount = linecount;
    meta->author = author;
    meta->title = title;
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct metadata meta;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    extract_metadata(file, &meta);

    printf("Filename: %s\n", meta.filename);
    printf("File Size: %d bytes\n", meta.filesize);
    printf("Line Count: %d\n", meta.linecount);
    printf("Author: %s\n", meta.author);
    printf("Title: %s\n", meta.title);

    fclose(file);
    free(meta.filename);
    free(meta.author);
    free(meta.title);

    return 0;
}
//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100

typedef struct {
    char author[50];
    char title[100];
    char genre[20];
} BookMetadata;

void extract_metadata(FILE *file, BookMetadata *metadata) {
    char line[MAX_LINE_LENGTH];
    int in_title = 0;
    int in_author = 0;
    int in_genre = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);

            if (in_title && line[i] == ':') {
                line[i] = '\0';
                strcpy(metadata->title + strlen(metadata->title), line + i + 1);
                in_title = 0;
            }

            if (in_author && line[i] != ' ') {
                metadata->author[strlen(metadata->author)] = line[i];
            }

            if (strcmp(line, "Title:") == 0) {
                in_title = 1;
                metadata->title[0] = '\0';
            }

            if (strcmp(line, "Author:") == 0) {
                in_author = 1;
                metadata->author[0] = '\0';
            }

            if (strcmp(line, "Genre:") == 0) {
                in_genre = 1;
                metadata->genre[0] = '\0';
            }
        }

        if (in_genre) {
            strcpy(metadata->genre, line);
            in_genre = 0;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <epub file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");

    if (!file) {
        perror("Error opening file");
        return 1;
    }

    BookMetadata metadata;
    extract_metadata(file, &metadata);

    printf("Romantic Reads:\n");
    printf("Title: %s\n", metadata.title);
    printf("Author: %s\n", metadata.author);
    printf("Genre: %s\n", metadata.genre);

    fclose(file);
    return 0;
}
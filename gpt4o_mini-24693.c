//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 256
#define MAX_FILES 100

typedef struct {
    char title[MAX_METADATA_SIZE];
    char author[MAX_METADATA_SIZE];
    char year[MAX_METADATA_SIZE];
    char genre[MAX_METADATA_SIZE];
    char comments[MAX_METADATA_SIZE];
} Metadata;

void init_metadata(Metadata *meta) {
    strcpy(meta->title, "Unknown");
    strcpy(meta->author, "Unknown");
    strcpy(meta->year, "Unknown");
    strcpy(meta->genre, "Unknown");
    strcpy(meta->comments, "No comments");
}

void print_metadata(const Metadata *meta) {
    printf("Title: %s\n", meta->title);
    printf("Author: %s\n", meta->author);
    printf("Year: %s\n", meta->year);
    printf("Genre: %s\n", meta->genre);
    printf("Comments: %s\n", meta->comments);
    printf("------------------------------\n");
}

void extract_metadata(const char *filename, Metadata *meta) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s.\n", filename);
        return;
    }

    char buffer[MAX_METADATA_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        if (strstr(buffer, "Title:")) {
            sscanf(buffer, "Title: %[^\n]", meta->title);
        } else if (strstr(buffer, "Author:")) {
            sscanf(buffer, "Author: %[^\n]", meta->author);
        } else if (strstr(buffer, "Year:")) {
            sscanf(buffer, "Year: %[^\n]", meta->year);
        } else if (strstr(buffer, "Genre:")) {
            sscanf(buffer, "Genre: %[^\n]", meta->genre);
        } else if (strstr(buffer, "Comments:")) {
            sscanf(buffer, "Comments: %[^\n]", meta->comments);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata metadata[MAX_FILES];
    int file_count = argc - 1;

    for (int i = 0; i < file_count; i++) {
        init_metadata(&metadata[i]);
        extract_metadata(argv[i + 1], &metadata[i]);
        printf("Metadata extracted from %s:\n", argv[i + 1]);
        print_metadata(&metadata[i]);
    }

    return EXIT_SUCCESS;
}
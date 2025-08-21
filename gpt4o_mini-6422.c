//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LENGTH 256
#define MAX_FILES 100

typedef struct {
    char title[MAX_METADATA_LENGTH];
    char artist[MAX_METADATA_LENGTH];
    char album[MAX_METADATA_LENGTH];
    char year[MAX_METADATA_LENGTH];
    char genre[MAX_METADATA_LENGTH];
} Metadata;

void extract_metadata(const char *file_name, Metadata *metadata) {
    // Simulate metadata extraction
    snprintf(metadata->title, MAX_METADATA_LENGTH, "Title of %s", file_name);
    snprintf(metadata->artist, MAX_METADATA_LENGTH, "Artist of %s", file_name);
    snprintf(metadata->album, MAX_METADATA_LENGTH, "Album of %s", file_name);
    snprintf(metadata->year, MAX_METADATA_LENGTH, "2023");
    snprintf(metadata->genre, MAX_METADATA_LENGTH, "Genre of %s", file_name);
}

void print_metadata(const Metadata *metadata) {
    printf("Title: %s\n", metadata->title);
    printf("Artist: %s\n", metadata->artist);
    printf("Album: %s\n", metadata->album);
    printf("Year: %s\n", metadata->year);
    printf("Genre: %s\n\n", metadata->genre);
}

void process_files(char *file_list[], int file_count) {
    Metadata metadata[MAX_FILES];

    for (int i = 0; i < file_count; i++) {
        extract_metadata(file_list[i], &metadata[i]);
    }

    for (int i = 0; i < file_count; i++) {
        printf("Metadata for file %d:\n", i + 1);
        print_metadata(&metadata[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *file_list[MAX_FILES];
    int file_count = 0;

    for (int i = 1; i < argc && file_count < MAX_FILES; i++) {
        file_list[file_count++] = argv[i];
    }

    process_files(file_list, file_count);

    return EXIT_SUCCESS;
}
//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 256
#define MAX_METADATA_LENGTH 512

typedef struct Metadata {
    char filename[MAX_FILENAME_LENGTH];
    char title[MAX_METADATA_LENGTH];
    char author[MAX_METADATA_LENGTH];
    char date[MAX_METADATA_LENGTH];
    char description[MAX_METADATA_LENGTH];
} Metadata;

void extract_metadata(const char *filename, Metadata *meta) {
    // Simulating extraction of metadata from a file
    snprintf(meta->filename, MAX_FILENAME_LENGTH, "%s", filename);
    snprintf(meta->title, MAX_METADATA_LENGTH, "Sample Title for %s", filename);
    snprintf(meta->author, MAX_METADATA_LENGTH, "Author of %s", filename);
    snprintf(meta->date, MAX_METADATA_LENGTH, "2023-10-01");
    snprintf(meta->description, MAX_METADATA_LENGTH, "This is a description of the file %s.", filename);
}

void display_metadata(const Metadata *meta) {
    printf("Filename: %s\n", meta->filename);
    printf("Title: %s\n", meta->title);
    printf("Author: %s\n", meta->author);
    printf("Date: %s\n", meta->date);
    printf("Description: %s\n", meta->description);
    printf("\n");
}

void process_files(char files[][MAX_FILENAME_LENGTH], int count) {
    Metadata meta;
    for (int i = 0; i < count; i++) {
        extract_metadata(files[i], &meta);
        display_metadata(&meta);
    }
}

int main(int argc, char *argv[]) {
    // Gratefully accept input files from command line arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char files[MAX_FILES][MAX_FILENAME_LENGTH];
    int file_count = argc - 1; 

    if (file_count > MAX_FILES) {
        fprintf(stderr, "Error: Maximum of %d files allowed.\n", MAX_FILES);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < file_count; i++) {
        snprintf(files[i], MAX_FILENAME_LENGTH, "%s", argv[i + 1]);
    }

    printf("Thank you for using the Metadata Extractor!\n");
    printf("Processing %d files...\n\n", file_count);

    // Processing the files to extract and display metadata
    process_files(files, file_count);

    printf("Metadata extraction completed successfully!\n");
    return EXIT_SUCCESS;
}
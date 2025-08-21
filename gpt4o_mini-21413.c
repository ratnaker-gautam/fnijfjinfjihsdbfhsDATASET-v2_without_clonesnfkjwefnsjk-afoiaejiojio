//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 256
#define MAX_METADATA_LENGTH 512

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    char title[MAX_METADATA_LENGTH];
    char author[MAX_METADATA_LENGTH];
    char description[MAX_METADATA_LENGTH];
} Metadata;

void extractMetadata(const char *filename, Metadata *metadata) {
    // Simulating metadata extraction; normally you'd parse a file here
    strcpy(metadata->filename, filename);
    snprintf(metadata->title, sizeof(metadata->title), "Sample Title for %s", filename);
    snprintf(metadata->author, sizeof(metadata->author), "Author of %s", filename);
    snprintf(metadata->description, sizeof(metadata->description), "Description of %s, a peace-themed piece of work.", filename);
}

void printMetadata(const Metadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Title: %s\n", metadata->title);
    printf("Author: %s\n", metadata->author);
    printf("Description: %s\n", metadata->description);
    printf("\n");
}

void loadFilenames(const char *directory, char filenames[MAX_FILES][MAX_FILENAME_LENGTH], int *count) {
    // Simulating file loading; we'd list actual directory contents in a real scenario
    // Here we'll just fill in some dummy filenames
    for (int i = 0; i < *count; i++) {
        snprintf(filenames[i], MAX_FILENAME_LENGTH, "%s/sample_file_%d.txt", directory, i + 1);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *directory = argv[1];
    char filenames[MAX_FILES][MAX_FILENAME_LENGTH];
    int fileCount = MAX_FILES; // Simulating that we know there are enough files

    // Load filenames from the given directory
    loadFilenames(directory, filenames, &fileCount);

    // Allocate memory for metadata
    Metadata *metadataArray = (Metadata *)malloc(fileCount * sizeof(Metadata));
    if (metadataArray == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Extract metadata
    for (int i = 0; i < fileCount; i++) {
        extractMetadata(filenames[i], &metadataArray[i]);
    }

    // Print extracted metadata
    printf("Extracted Metadata:\n");
    for (int i = 0; i < fileCount; i++) {
        printMetadata(&metadataArray[i]);
    }

    // Clean up
    free(metadataArray);
    return EXIT_SUCCESS;
}
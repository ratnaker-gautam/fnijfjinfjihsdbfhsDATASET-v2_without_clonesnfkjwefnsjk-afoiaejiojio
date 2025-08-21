//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold metadata information
typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int year;
    char genre[50];
    int trackNumber;
} Metadata;

// Function prototypes
void extractMetadata(const char *fileName, Metadata *meta);
void printMetadata(const Metadata *meta);
void cleanBuffer(char *buffer, size_t size);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata meta;
    extractMetadata(argv[1], &meta);
    printMetadata(&meta);

    return EXIT_SUCCESS;
}

// Function to extract metadata from a given file
void extractMetadata(const char *fileName, Metadata *meta) {
    // Simulated extraction, populate metadata with some example data
    // In a real application, you would read actual metadata from files
    strcpy(meta->title, "Example Song");
    strcpy(meta->artist, "Example Artist");
    strcpy(meta->album, "Example Album");
    meta->year = 2023;
    strcpy(meta->genre, "Rock");
    meta->trackNumber = 1;
}

// Function to print the extracted metadata
void printMetadata(const Metadata *meta) {
    printf("Metadata Information:\n");
    printf("=====================\n");
    printf("Title       : %s\n", meta->title);
    printf("Artist      : %s\n", meta->artist);
    printf("Album       : %s\n", meta->album);
    printf("Year        : %d\n", meta->year);
    printf("Genre       : %s\n", meta->genre);
    printf("Track Number: %d\n", meta->trackNumber);
}

// Function to clean buffer to prevent buffer overflow or security issues
void cleanBuffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}
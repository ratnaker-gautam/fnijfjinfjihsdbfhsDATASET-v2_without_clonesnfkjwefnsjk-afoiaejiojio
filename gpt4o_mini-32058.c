//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int year;
    float duration; // Duration in minutes
} Metadata;

void displayMetadata(Metadata* meta) {
    printf("=== Metadata ===\n");
    printf("Title: %s\n", meta->title);
    printf("Artist: %s\n", meta->artist);
    printf("Album: %s\n", meta->album);
    printf("Year: %d\n", meta->year);
    printf("Duration: %.2f minutes\n", meta->duration);
    printf("=================\n");
}

void extractMetadata(const char* filename, Metadata* meta) {
    // Simulate metadata extraction for the sake of example
    // In a real-world application, we would read from the file
    
    snprintf(meta->title, sizeof(meta->title), "Song from %s", filename);
    snprintf(meta->artist, sizeof(meta->artist), "Artist %s", filename);
    snprintf(meta->album, sizeof(meta->album), "Album %s", filename);
    meta->year = 2023;  // Current year stamp
    meta->duration = (float)(rand() % 300 + 120) / 60; // Duration between 2 to 5 minutes
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <audio file names>\n", argv[0]);
        return 1;
    }

    Metadata* metadataArray = malloc((argc - 1) * sizeof(Metadata));
    if (!metadataArray) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        printf("Extracting metadata for file: %s\n", argv[i]);
        extractMetadata(argv[i], &metadataArray[i - 1]);
        displayMetadata(&metadataArray[i - 1]);
    }

    free(metadataArray);
    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_METADATA 100

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    char year[5];
    char genre[50];
} Metadata;

void extractMetadata(const char *filename, Metadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, file)) {
        if (strncmp(buffer, "Title:", 6) == 0) {
            strncpy(metadata->title, buffer + 6, sizeof(metadata->title) - 1);
            metadata->title[strcspn(metadata->title, "\n")] = '\0'; // Remove newline
        } else if (strncmp(buffer, "Artist:", 7) == 0) {
            strncpy(metadata->artist, buffer + 7, sizeof(metadata->artist) - 1);
            metadata->artist[strcspn(metadata->artist, "\n")] = '\0'; // Remove newline
        } else if (strncmp(buffer, "Album:", 6) == 0) {
            strncpy(metadata->album, buffer + 6, sizeof(metadata->album) - 1);
            metadata->album[strcspn(metadata->album, "\n")] = '\0'; // Remove newline
        } else if (strncmp(buffer, "Year:", 5) == 0) {
            strncpy(metadata->year, buffer + 5, sizeof(metadata->year) - 1);
            metadata->year[strcspn(metadata->year, "\n")] = '\0'; // Remove newline
        } else if (strncmp(buffer, "Genre:", 6) == 0) {
            strncpy(metadata->genre, buffer + 6, sizeof(metadata->genre) - 1);
            metadata->genre[strcspn(metadata->genre, "\n")] = '\0'; // Remove newline
        }
    }

    fclose(file);
}

void printMetadata(const Metadata *metadata) {
    printf("Metadata Info:\n");
    printf("Title:  %s\n", metadata->title);
    printf("Artist: %s\n", metadata->artist);
    printf("Album:  %s\n", metadata->album);
    printf("Year:   %s\n", metadata->year);
    printf("Genre:  %s\n", metadata->genre);
}

void saveMetadataToFile(const Metadata *metadata, const char *output_file) {
    FILE *file = fopen(output_file, "w");
    if (!file) {
        fprintf(stderr, "Could not open output file: %s\n", output_file);
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Title: %s\n", metadata->title);
    fprintf(file, "Artist: %s\n", metadata->artist);
    fprintf(file, "Album: %s\n", metadata->album);
    fprintf(file, "Year: %s\n", metadata->year);
    fprintf(file, "Genre: %s\n", metadata->genre);

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];
    Metadata metadata = {0};

    extractMetadata(input_file, &metadata);
    printMetadata(&metadata);
    saveMetadataToFile(&metadata, output_file);

    return 0;
}
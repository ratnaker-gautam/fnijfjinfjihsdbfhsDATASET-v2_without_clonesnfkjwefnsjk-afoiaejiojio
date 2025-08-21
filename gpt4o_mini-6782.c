//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_METADATA 10
#define METADATA_LENGTH 256

typedef struct {
    char title[METADATA_LENGTH];
    char artist[METADATA_LENGTH];
    char album[METADATA_LENGTH];
    int year;
    char genre[METADATA_LENGTH];
} Metadata;

void extractMetadata(const char *filename, Metadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        if (strstr(buffer, "Title:") != NULL) {
            sscanf(buffer, "Title: %[^\n]", metadata->title);
        } else if (strstr(buffer, "Artist:") != NULL) {
            sscanf(buffer, "Artist: %[^\n]", metadata->artist);
        } else if (strstr(buffer, "Album:") != NULL) {
            sscanf(buffer, "Album: %[^\n]", metadata->album);
        } else if (strstr(buffer, "Year:") != NULL) {
            sscanf(buffer, "Year: %d", &metadata->year);
        } else if (strstr(buffer, "Genre:") != NULL) {
            sscanf(buffer, "Genre: %[^\n]", metadata->genre);
        }
    }

    fclose(file);
}

void displayMetadata(const Metadata *metadata) {
    printf("Metadata Information:\n");
    printf("----------------------\n");
    printf("Title:  %s\n", metadata->title);
    printf("Artist: %s\n", metadata->artist);
    printf("Album:  %s\n", metadata->album);
    printf("Year:   %d\n", metadata->year);
    printf("Genre:  %s\n", metadata->genre);
    printf("----------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata metadata = {0};
    extractMetadata(argv[1], &metadata);
    displayMetadata(&metadata);

    return EXIT_SUCCESS;
}
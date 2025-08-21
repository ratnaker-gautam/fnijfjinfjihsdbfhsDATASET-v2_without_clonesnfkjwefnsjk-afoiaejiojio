//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_METADATA 256

typedef struct {
    char filename[100];
    char title[MAX_METADATA];
    char artist[MAX_METADATA];
    char album[MAX_METADATA];
    int year;
    char genre[MAX_METADATA];
} Metadata;

void extractMetadata(const char* filename, Metadata* metadata) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    fscanf(file, "%99[^\n]\n", metadata->title);
    fscanf(file, "%99[^\n]\n", metadata->artist);
    fscanf(file, "%99[^\n]\n", metadata->album);
    fscanf(file, "%d\n", &metadata->year);
    fscanf(file, "%99[^\n]\n", metadata->genre);
    strncpy(metadata->filename, filename, sizeof(metadata->filename) - 1);
    fclose(file);
}

void printMetadata(const Metadata* metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Title: %s\n", metadata->title);
    printf("Artist: %s\n", metadata->artist);
    printf("Album: %s\n", metadata->album);
    printf("Year: %d\n", metadata->year);
    printf("Genre: %s\n", metadata->genre);
}

void writeMetadataToFile(const Metadata* metadata) {
    FILE *file = fopen("output.txt", "a+");
    if (file) {
        fprintf(file, "Filename: %s\n", metadata->filename);
        fprintf(file, "Title: %s\n", metadata->title);
        fprintf(file, "Artist: %s\n", metadata->artist);
        fprintf(file, "Album: %s\n", metadata->album);
        fprintf(file, "Year: %d\n", metadata->year);
        fprintf(file, "Genre: %s\n", metadata->genre);
        fprintf(file, "------------------------\n");
        fclose(file);
    } else {
        perror("Failed to open output file");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata metadata[MAX_FILES];
    int count = 0;

    for (int i = 1; i < argc && count < MAX_FILES; i++) {
        extractMetadata(argv[i], &metadata[count]);
        if (strlen(metadata[count].title) > 0) {
            printMetadata(&metadata[count]);
            writeMetadataToFile(&metadata[count]);
            count++;
        } else {
            printf("No valid metadata found in: %s\n", argv[i]);
        }
    }

    printf("\nProcessed %d file(s).\n", count);
    return EXIT_SUCCESS;
}
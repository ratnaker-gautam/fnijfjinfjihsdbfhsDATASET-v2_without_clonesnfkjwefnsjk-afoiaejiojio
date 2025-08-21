//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 1024

typedef struct {
    char title[256];
    char artist[256];
    char album[256];
    int year;
    char genre[256];
} Metadata;

void print_metadata(const Metadata *meta) {
    printf("Title: %s\n", meta->title);
    printf("Artist: %s\n", meta->artist);
    printf("Album: %s\n", meta->album);
    printf("Year: %d\n", meta->year);
    printf("Genre: %s\n", meta->genre);
}

int extract_metadata(const char *filename, Metadata *meta) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    // Here we assume that metadata is stored in the last 1KB of the file
    fseek(file, -MAX_METADATA_SIZE, SEEK_END);
    fread(meta, sizeof(Metadata), 1, file);
    
    fclose(file);

    // Additional logic to ensure year is valid
    if (meta->year < 1900 || meta->year > 2100) {
        fprintf(stderr, "Invalid year in metadata\n");
        return -1;
    }

    return 0;
}

void clear_metadata(Metadata *meta) {
    memset(meta, 0, sizeof(Metadata));
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Metadata meta;
    clear_metadata(&meta);

    if (extract_metadata(argv[1], &meta) != 0) {
        return 1; // Error in extraction
    }

    print_metadata(&meta);

    return 0;
}
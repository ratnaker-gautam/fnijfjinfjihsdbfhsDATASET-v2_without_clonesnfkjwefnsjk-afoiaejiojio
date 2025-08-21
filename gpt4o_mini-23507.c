//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LINES 100
#define MAX_LINE_LENGTH 256

// Structure to hold metadata information
typedef struct {
    char title[MAX_LINE_LENGTH];
    char artist[MAX_LINE_LENGTH];
    char album[MAX_LINE_LENGTH];
    unsigned int year;
    char genre[MAX_LINE_LENGTH];
} Metadata;

// Function to parse metadata from a given file
int parse_metadata(const char *filename, Metadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Title:")) {
            sscanf(line, "Title: %[^\n]", metadata->title);
        } else if (strstr(line, "Artist:")) {
            sscanf(line, "Artist: %[^\n]", metadata->artist);
        } else if (strstr(line, "Album:")) {
            sscanf(line, "Album: %[^\n]", metadata->album);
        } else if (strstr(line, "Year:")) {
            sscanf(line, "Year: %u", &metadata->year);
        } else if (strstr(line, "Genre:")) {
            sscanf(line, "Genre: %[^\n]", metadata->genre);
        }
    }

    fclose(file);
    return 0;
}

// Function to display metadata
void display_metadata(const Metadata *metadata) {
    printf("Metadata Information:\n");
    printf("Title: %s\n", metadata->title);
    printf("Artist: %s\n", metadata->artist);
    printf("Album: %s\n", metadata->album);
    printf("Year: %u\n", metadata->year);
    printf("Genre: %s\n", metadata->genre);
}

// Function to save metadata to a new file
int save_metadata(const char *output_filename, const Metadata *metadata) {
    FILE *file = fopen(output_filename, "w");
    if (!file) {
        fprintf(stderr, "Error: Could not create file %s\n", output_filename);
        return -1;
    }

    fprintf(file, "Title: %s\n", metadata->title);
    fprintf(file, "Artist: %s\n", metadata->artist);
    fprintf(file, "Album: %s\n", metadata->album);
    fprintf(file, "Year: %u\n", metadata->year);
    fprintf(file, "Genre: %s\n", metadata->genre);
    
    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_metadata_file> <output_metadata_file>\n", argv[0]);
        return 1;
    }

    Metadata metadata = {0}; // Initialize metadata
    if (parse_metadata(argv[1], &metadata) == -1) {
        return 1;
    }

    display_metadata(&metadata);

    if (save_metadata(argv[2], &metadata) == -1) {
        return 1;
    }

    printf("Metadata saved successfully to %s\n", argv[2]);
    return 0;
}
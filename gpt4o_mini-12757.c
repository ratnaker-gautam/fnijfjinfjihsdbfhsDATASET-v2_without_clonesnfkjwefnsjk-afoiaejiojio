//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[256];
    char artist[256];
    char album[256];
    int year;
    char genre[256];
    long duration;  // Duration in seconds
} Metadata;

void initialize_metadata(Metadata *metadata) {
    strcpy(metadata->title, "Unknown Title");
    strcpy(metadata->artist, "Unknown Artist");
    strcpy(metadata->album, "Unknown Album");
    metadata->year = 0;
    strcpy(metadata->genre, "Unknown Genre");
    metadata->duration = 0;
}

void print_metadata(const Metadata *metadata) {
    printf("Title: %s\n", metadata->title);
    printf("Artist: %s\n", metadata->artist);
    printf("Album: %s\n", metadata->album);
    printf("Year: %d\n", metadata->year);
    printf("Genre: %s\n", metadata->genre);
    printf("Duration: %ld seconds\n", metadata->duration);
}

void parse_metadata(const char *filename, Metadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[512];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Title:", 6) == 0) {
            sscanf(line + 6, "%255[^\n]", metadata->title);
        } else if (strncmp(line, "Artist:", 7) == 0) {
            sscanf(line + 7, "%255[^\n]", metadata->artist);
        } else if (strncmp(line, "Album:", 6) == 0) {
            sscanf(line + 6, "%255[^\n]", metadata->album);
        } else if (strncmp(line, "Year:", 5) == 0) {
            sscanf(line + 5, "%d", &metadata->year);
        } else if (strncmp(line, "Genre:", 6) == 0) {
            sscanf(line + 6, "%255[^\n]", metadata->genre);
        } else if (strncmp(line, "Duration:", 9) == 0) {
            sscanf(line + 9, "%ld", &metadata->duration);
        }
    }

    fclose(file);
}

void update_metadata(Metadata *metadata) {
    char input[256];
    printf("Update metadata (leave blank to keep current value):\n");

    printf("Title (%s): ", metadata->title);
    fgets(input, sizeof(input), stdin);
    if (strcmp(input, "\n") != 0) {
        sscanf(input, "%255[^\n]", metadata->title);
    }

    printf("Artist (%s): ", metadata->artist);
    fgets(input, sizeof(input), stdin);
    if (strcmp(input, "\n") != 0) {
        sscanf(input, "%255[^\n]", metadata->artist);
    }

    printf("Album (%s): ", metadata->album);
    fgets(input, sizeof(input), stdin);
    if (strcmp(input, "\n") != 0) {
        sscanf(input, "%255[^\n]", metadata->album);
    }

    printf("Year (%d): ", metadata->year);
    fgets(input, sizeof(input), stdin);
    if (strcmp(input, "\n") != 0) {
        sscanf(input, "%d", &metadata->year);
    }

    printf("Genre (%s): ", metadata->genre);
    fgets(input, sizeof(input), stdin);
    if (strcmp(input, "\n") != 0) {
        sscanf(input, "%255[^\n]", metadata->genre);
    }

    printf("Duration (%ld seconds): ", metadata->duration);
    fgets(input, sizeof(input), stdin);
    if (strcmp(input, "\n") != 0) {
        sscanf(input, "%ld", &metadata->duration);
    }
}

void save_metadata(const char *filename, const Metadata *metadata) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    fprintf(file, "Title: %s\n", metadata->title);
    fprintf(file, "Artist: %s\n", metadata->artist);
    fprintf(file, "Album: %s\n", metadata->album);
    fprintf(file, "Year: %d\n", metadata->year);
    fprintf(file, "Genre: %s\n", metadata->genre);
    fprintf(file, "Duration: %ld\n", metadata->duration);

    fclose(file);
}

int main() {
    Metadata metadata;
    
    initialize_metadata(&metadata);
    
    const char *filename = "metadata.txt";
    parse_metadata(filename, &metadata);
    print_metadata(&metadata);
    
    update_metadata(&metadata);
    print_metadata(&metadata);
    
    save_metadata(filename, &metadata);
    
    printf("Metadata saved to %s\n", filename);
    return 0;
}
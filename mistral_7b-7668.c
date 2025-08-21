//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Metadata structure for our old-school game files
typedef struct {
    char game_name[32];
    int num_levels;
    char levels[32][16];
} game_metadata;

// Function to extract metadata from an old-school game file
int extract_metadata(const char* filename, game_metadata* metadata) {
    FILE* file = fopen(filename, "rb");

    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return -1;
    }

    // Magic number to identify the file format
    char file_header[4];
    fread(file_header, sizeof(char), 4, file);

    if (strncmp(file_header, "OLDG", 4) != 0) {
        fprintf(stderr, "Invalid file format: %s\n", filename);
        fclose(file);
        return -1;
    }

    fread(metadata, sizeof(game_metadata), 1, file);
    fclose(file);

    // Print extracted metadata
    printf("Game name: %s\n", metadata->game_name);
    printf("Number of levels: %d\n", metadata->num_levels);

    for (int i = 0; i < metadata->num_levels; i++) {
        printf("Level %d: %s\n", i + 1, metadata->levels[i]);
    }

    return 0;
}

// Main function to test our metadata extractor
int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <game_file>\n", argv[0]);
        return 1;
    }

    game_metadata metadata;
    int result = extract_metadata(argv[1], &metadata);

    if (result != 0) {
        printf("Error extracting metadata from file: %s\n", argv[1]);
        return result;
    }

    return 0;
}
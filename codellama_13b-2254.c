//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: genius
// A C Metadata Extractor program in a genius style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures for holding information
struct metadata {
    char title[100];
    char artist[100];
    char album[100];
    char year[5];
    char genre[20];
};

struct song {
    char title[100];
    char artist[100];
    char album[100];
    char year[5];
    char genre[20];
    int duration;
    char *path;
};

// Function to extract metadata from a file
void extract_metadata(struct song *song) {
    // Open the file
    FILE *file = fopen(song->path, "r");
    if (!file) {
        printf("Error: Unable to open file\n");
        return;
    }

    // Read the metadata from the file
    char buffer[100];
    while (fgets(buffer, 100, file)) {
        if (strncmp(buffer, "title", 5) == 0) {
            strncpy(song->title, buffer + 6, 94);
        } else if (strncmp(buffer, "artist", 6) == 0) {
            strncpy(song->artist, buffer + 7, 93);
        } else if (strncmp(buffer, "album", 5) == 0) {
            strncpy(song->album, buffer + 6, 94);
        } else if (strncmp(buffer, "year", 4) == 0) {
            strncpy(song->year, buffer + 5, 4);
        } else if (strncmp(buffer, "genre", 5) == 0) {
            strncpy(song->genre, buffer + 6, 19);
        }
    }

    // Close the file
    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the file path is provided
    if (argc != 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    // Create a new song structure
    struct song song;

    // Set the path of the file
    song.path = argv[1];

    // Extract the metadata from the file
    extract_metadata(&song);

    // Print the metadata
    printf("Title: %s\n", song.title);
    printf("Artist: %s\n", song.artist);
    printf("Album: %s\n", song.album);
    printf("Year: %s\n", song.year);
    printf("Genre: %s\n", song.genre);

    return 0;
}
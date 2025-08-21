//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a music library entry
typedef struct {
    char *title;
    char *artist;
    char *album;
    int year;
    int track_number;
} MusicLibraryEntry;

// Define the maximum number of entries in the music library
#define MAX_ENTRIES 100

// Create an array of music library entries
MusicLibraryEntry library[MAX_ENTRIES];

// Initialize the music library
void init_library() {
    // Set all the entries to NULL
    for (int i = 0; i < MAX_ENTRIES; i++) {
        library[i].title = NULL;
        library[i].artist = NULL;
        library[i].album = NULL;
        library[i].year = 0;
        library[i].track_number = 0;
    }
}

// Add a new entry to the music library
void add_entry(char *title, char *artist, char *album, int year, int track_number) {
    // Find the first empty entry in the library
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (library[i].title == NULL) {
            break;
        }
    }

    // If there is no empty entry, return an error
    if (i == MAX_ENTRIES) {
        printf("Error: Music library is full.\n");
        return;
    }

    // Allocate memory for the new entry
    library[i].title = malloc(strlen(title) + 1);
    library[i].artist = malloc(strlen(artist) + 1);
    library[i].album = malloc(strlen(album) + 1);

    // Copy the data into the new entry
    strcpy(library[i].title, title);
    strcpy(library[i].artist, artist);
    strcpy(library[i].album, album);
    library[i].year = year;
    library[i].track_number = track_number;
}

// Print the music library
void print_library() {
    // Loop through the entries in the library
    for (int i = 0; i < MAX_ENTRIES; i++) {
        // If the entry is empty, skip it
        if (library[i].title == NULL) {
            continue;
        }

        // Print the entry
        printf("%s - %s - %s - %d - %d\n",
            library[i].title,
            library[i].artist,
            library[i].album,
            library[i].year,
            library[i].track_number);
    }
}

// Free the memory allocated for the music library
void free_library() {
    // Loop through the entries in the library
    for (int i = 0; i < MAX_ENTRIES; i++) {
        // If the entry is not empty, free the memory allocated for it
        if (library[i].title != NULL) {
            free(library[i].title);
            free(library[i].artist);
            free(library[i].album);
        }
    }
}

// Main function
int main() {
    // Initialize the music library
    init_library();

    // Add some entries to the music library
    add_entry("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1);
    add_entry("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 4);
    add_entry("Hotel California", "The Eagles", "Hotel California", 1976, 3);
    add_entry("Thriller", "Michael Jackson", "Thriller", 1982, 1);

    // Print the music library
    print_library();

    // Free the memory allocated for the music library
    free_library();

    return 0;
}
//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a string
#define MAX_STRING_LENGTH 256

// Define the maximum number of songs in the library
#define MAX_SONGS 100

// Define the structure of a song
typedef struct song {
    char title[MAX_STRING_LENGTH];
    char artist[MAX_STRING_LENGTH];
    int year;
    int length; // In seconds
} Song;

// Define the structure of the library
typedef struct library {
    Song songs[MAX_SONGS];
    int num_songs;
} Library;

// Create a new library
Library *create_library() {
    Library *library = malloc(sizeof(Library));
    if (library == NULL) {
        return NULL;
    }

    library->num_songs = 0;

    return library;
}

// Add a song to the library
int add_song(Library *library, Song song) {
    if (library == NULL) {
        return -1;
    }

    if (library->num_songs >= MAX_SONGS) {
        return -1;
    }

    library->songs[library->num_songs] = song;
    library->num_songs++;

    return 0;
}

// Remove a song from the library
int remove_song(Library *library, int index) {
    if (library == NULL) {
        return -1;
    }

    if (index < 0 || index >= library->num_songs) {
        return -1;
    }

    for (int i = index; i < library->num_songs - 1; i++) {
        library->songs[i] = library->songs[i + 1];
    }

    library->num_songs--;

    return 0;
}

// Print the library
void print_library(Library *library) {
    if (library == NULL) {
        return;
    }

    for (int i = 0; i < library->num_songs; i++) {
        Song song = library->songs[i];
        printf("%d. %s - %s (%d, %d seconds)\n", i + 1, song.title, song.artist, song.year, song.length);
    }
}

// Free the library
void free_library(Library *library) {
    if (library == NULL) {
        return;
    }

    free(library);
}

// Main function
int main() {
    // Create a new library
    Library *library = create_library();

    // Add some songs to the library
    Song song1 = {"Bohemian Rhapsody", "Queen", 1975, 360};
    add_song(library, song1);

    Song song2 = {"Stairway to Heaven", "Led Zeppelin", 1971, 480};
    add_song(library, song2);

    Song song3 = {"Hotel California", "The Eagles", 1976, 390};
    add_song(library, song3);

    // Print the library
    print_library(library);

    // Remove a song from the library
    remove_song(library, 1);

    // Print the library again
    print_library(library);

    // Free the library
    free_library(library);

    return 0;
}
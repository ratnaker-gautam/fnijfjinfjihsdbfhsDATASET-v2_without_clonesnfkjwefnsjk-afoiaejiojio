//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of songs to be stored in the library
#define MAX_SONGS 100

// Define the song data structure
typedef struct {
    char title[50];           // Title of the song
    char artist[50];          // Artist of the song
    char genre[50];           // Genre of the song
    int year_released;        // Year the song was released
    int duration;            // Duration of the song in seconds
} song_t;

// Define the library data structure
typedef struct {
    song_t songs[MAX_SONGS];  // Array of songs in the library
    int num_songs;            // Number of songs in the library
} library_t;

// Function to create a new library
library_t* create_library() {
    library_t* library = (library_t*)malloc(sizeof(library_t));
    if (library == NULL) {
        return NULL;
    }
    library->num_songs = 0;
    return library;
}

// Function to add a song to the library
int add_song(library_t* library, song_t* song) {
    if (library == NULL || song == NULL) {
        return -1;
    }
    if (library->num_songs >= MAX_SONGS) {
        return -2;
    }
    library->songs[library->num_songs++] = *song;
    return 0;
}

// Function to remove a song from the library
int remove_song(library_t* library, int index) {
    if (library == NULL || index < 0 || index >= library->num_songs) {
        return -1;
    }
    for (int i = index; i < library->num_songs - 1; i++) {
        library->songs[i] = library->songs[i + 1];
    }
    library->num_songs--;
    return 0;
}

// Function to print the library
void print_library(library_t* library) {
    if (library == NULL) {
        return;
    }
    printf("Cyberpunk Music Library:\n");
    for (int i = 0; i < library->num_songs; i++) {
        printf("\t%d. %s by %s (%s, %d, %d seconds)\n", i + 1, library->songs[i].title, library->songs[i].artist, library->songs[i].genre, library->songs[i].year_released, library->songs[i].duration);
    }
}

// Function to free the library
void free_library(library_t* library) {
    if (library == NULL) {
        return;
    }
    free(library);
}

// Main function
int main() {
    // Create a new library
    library_t* library = create_library();

    // Add some songs to the library
    song_t song1 = {"Neon Lights", "Cyberpunk 2077", "Synthwave", 2020, 180};
    song_t song2 = {"Blade Runner", "Vangelis", "Electronica", 1982, 240};
    song_t song3 = {"Ghost in the Shell", "Ken Ishii", "Techno", 1995, 150};
    add_song(library, &song1);
    add_song(library, &song2);
    add_song(library, &song3);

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
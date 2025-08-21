//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store music library data
typedef struct music_library {
    char title[50];
    char artist[50];
    char genre[50];
    int year;
    int track_number;
} music_library_t;

// Function to add a new song to the music library
void add_song(music_library_t *library, char *title, char *artist, char *genre, int year, int track_number) {
    strcpy(library->title, title);
    strcpy(library->artist, artist);
    strcpy(library->genre, genre);
    library->year = year;
    library->track_number = track_number;
}

// Function to print the music library
void print_library(music_library_t *library) {
    printf("Title: %s\n", library->title);
    printf("Artist: %s\n", library->artist);
    printf("Genre: %s\n", library->genre);
    printf("Year: %d\n", library->year);
    printf("Track number: %d\n", library->track_number);
    printf("\n");
}

// Function to search for a song in the music library by title and artist
music_library_t *search_song(music_library_t *library, char *title, char *artist) {
    for (int i = 0; i < 100; i++) {
        if (strcmp(library[i].title, title) == 0 && strcmp(library[i].artist, artist) == 0) {
            return &library[i];
        }
    }
    return NULL;
}

// Main function
int main() {
    // Create a music library with 100 songs
    music_library_t library[100];

    // Add some songs to the library
    add_song(&library[0], "Bohemian Rhapsody", "Queen", "Rock", 1975, 1);
    add_song(&library[1], "Stairway to Heaven", "Led Zeppelin", "Rock", 1971, 1);
    add_song(&library[2], "Hotel California", "Eagles", "Rock", 1976, 2);
    add_song(&library[3], "Smells Like Teen Spirit", "Nirvana", "Grunge", 1991, 1);
    add_song(&library[4], "Imagine", "John Lennon", "Pop", 1971, 3);

    // Print the music library
    for (int i = 0; i < 100; i++) {
        print_library(&library[i]);
    }

    // Search for a song in the music library by title and artist
    music_library_t *song = search_song(library, "Bohemian Rhapsody", "Queen");

    // If the song was found, print its information
    if (song != NULL) {
        printf("Found song:\n");
        print_library(song);
    } else {
        printf("Song not found.\n");
    }

    return 0;
}
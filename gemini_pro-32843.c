//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the details of a single music track
struct MusicTrack {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    char genre[50];
};

// Structure to store the entire music library
struct MusicLibrary {
    struct MusicTrack tracks[100];
    int numTracks;
};

// Function to add a new music track to the library
void addMusicTrack(struct MusicLibrary *library, char *title, char *artist, char *album, int year, char *genre) {
    // Check if the library is full
    if (library->numTracks == 100) {
        printf("Error: Library is full.\n");
        return;
    }

    // Copy the details of the new track into the library
    strcpy(library->tracks[library->numTracks].title, title);
    strcpy(library->tracks[library->numTracks].artist, artist);
    strcpy(library->tracks[library->numTracks].album, album);
    library->tracks[library->numTracks].year = year;
    strcpy(library->tracks[library->numTracks].genre, genre);

    // Increment the number of tracks in the library
    library->numTracks++;
}

// Function to search for a music track in the library by title
struct MusicTrack *searchMusicTrackByTitle(struct MusicLibrary *library, char *title) {
    // Iterate over the tracks in the library
    for (int i = 0; i < library->numTracks; i++) {
        // Compare the title of the current track to the search term
        if (strcmp(library->tracks[i].title, title) == 0) {
            // Return a pointer to the current track
            return &library->tracks[i];
        }
    }

    // If the track was not found, return NULL
    return NULL;
}

// Function to print the details of a music track
void printMusicTrack(struct MusicTrack *track) {
    printf("Title: %s\n", track->title);
    printf("Artist: %s\n", track->artist);
    printf("Album: %s\n", track->album);
    printf("Year: %d\n", track->year);
    printf("Genre: %s\n", track->genre);
}

// Function to print the entire music library
void printMusicLibrary(struct MusicLibrary *library) {
    // Iterate over the tracks in the library
    for (int i = 0; i < library->numTracks; i++) {
        // Print the details of the current track
        printMusicTrack(&library->tracks[i]);
        printf("\n");
    }
}

// Main function
int main() {
    // Create a new music library
    struct MusicLibrary library;
    library.numTracks = 0;

    // Add some music tracks to the library
    addMusicTrack(&library, "Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, "Rock");
    addMusicTrack(&library, "Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, "Rock");
    addMusicTrack(&library, "Imagine", "John Lennon", "Imagine", 1971, "Pop");
    addMusicTrack(&library, "What a Wonderful World", "Louis Armstrong", "Louis Armstrong Sings the Blues", 1968, "Jazz");
    addMusicTrack(&library, "Thriller", "Michael Jackson", "Thriller", 1982, "Pop");

    // Print the entire music library
    printMusicLibrary(&library);

    // Search for a music track by title
    struct MusicTrack *track = searchMusicTrackByTitle(&library, "Bohemian Rhapsody");

    // Print the details of the track that was found
    if (track != NULL) {
        printf("\nTrack found:\n");
        printMusicTrack(track);
    } else {
        printf("\nTrack not found.\n");
    }

    return 0;
}
//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a music track
struct track {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int duration;
};

// Structure to represent a music library
struct library {
    struct track tracks[100];
    int num_tracks;
};

// Function to add a track to a library
void add_track(struct library *library, struct track track) {
    // Check if the library is full
    if (library->num_tracks == 100) {
        printf("Error: library is full\n");
        return;
    }

    // Add the track to the library
    library->tracks[library->num_tracks] = track;
    library->num_tracks++;
}

// Function to print a track
void print_track(struct track track) {
    printf("%s by %s from the album %s (%d, %d seconds)\n",
        track.title, track.artist, track.album, track.year, track.duration);
}

// Function to print a library
void print_library(struct library library) {
    for (int i = 0; i < library.num_tracks; i++) {
        print_track(library.tracks[i]);
    }
}

// Function to sort a library by title
void sort_library_by_title(struct library *library) {
    // Sort the tracks by title using bubble sort
    for (int i = 0; i < library->num_tracks - 1; i++) {
        for (int j = 0; j < library->num_tracks - i - 1; j++) {
            if (strcmp(library->tracks[j].title, library->tracks[j + 1].title) > 0) {
                struct track temp = library->tracks[j];
                library->tracks[j] = library->tracks[j + 1];
                library->tracks[j + 1] = temp;
            }
        }
    }
}

// Function to search for a track in a library by title
struct track *search_track_by_title(struct library library, char *title) {
    // Search for the track using linear search
    for (int i = 0; i < library.num_tracks; i++) {
        if (strcmp(library.tracks[i].title, title) == 0) {
            return &library.tracks[i];
        }
    }

    // Track not found
    return NULL;
}

// Main function
int main() {
    // Create a music library
    struct library library;
    library.num_tracks = 0;

    // Add some tracks to the library
    add_track(&library, (struct track) {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 360});
    add_track(&library, (struct track) {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 480});
    add_track(&library, (struct track) {"Hotel California", "Eagles", "Hotel California", 1976, 395});
    add_track(&library, (struct track) {"Imagine", "John Lennon", "Imagine", 1971, 180});
    add_track(&library, (struct track) {"Strawberry Fields Forever", "The Beatles", "Sgt. Pepper's Lonely Hearts Club Band", 1967, 360});

    // Print the library
    printf("Music Library:\n");
    print_library(library);

    // Sort the library by title
    sort_library_by_title(&library);

    // Print the sorted library
    printf("\nSorted Music Library by Title:\n");
    print_library(library);

    // Search for a track by title
    char *title = "Strawberry Fields Forever";
    struct track *track = search_track_by_title(library, title);
    if (track != NULL) {
        printf("\nTrack found:\n");
        print_track(*track);
    } else {
        printf("\nTrack not found.\n");
    }

    return 0;
}
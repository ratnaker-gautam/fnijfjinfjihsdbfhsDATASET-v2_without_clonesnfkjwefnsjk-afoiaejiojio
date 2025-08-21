//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of music tracks that can be stored in the library
#define MAX_TRACKS 1000

// Define the structure of a music track
typedef struct {
    char title[50];
    char artist[50];
    char genre[20];
    int duration;
    int year;
} Track;

// Define the music library
typedef struct {
    Track tracks[MAX_TRACKS];
    int num_tracks;
} Library;

// Initialize the music library
void init_library(Library* lib) {
    lib->num_tracks = 0;
}

// Add a music track to the library
void add_track(Library* lib, Track track) {
    if (lib->num_tracks < MAX_TRACKS) {
        lib->tracks[lib->num_tracks] = track;
        lib->num_tracks++;
    } else {
        printf("Library is full. Cannot add more tracks.\n");
    }
}

// Search for a track in the library by title
int search_by_title(Library* lib, char* title) {
    int i;
    for (i = 0; i < lib->num_tracks; i++) {
        if (strcmp(lib->tracks[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

// Search for a track in the library by artist
int search_by_artist(Library* lib, char* artist) {
    int i;
    for (i = 0; i < lib->num_tracks; i++) {
        if (strcmp(lib->tracks[i].artist, artist) == 0) {
            return i;
        }
    }
    return -1;
}

// Search for a track in the library by genre
int search_by_genre(Library* lib, char* genre) {
    int i;
    for (i = 0; i < lib->num_tracks; i++) {
        if (strcmp(lib->tracks[i].genre, genre) == 0) {
            return i;
        }
    }
    return -1;
}

// Display all tracks in the library
void display_library(Library* lib) {
    int i;
    for (i = 0; i < lib->num_tracks; i++) {
        printf("Track %d:\n", i+1);
        printf("Title: %s\n", lib->tracks[i].title);
        printf("Artist: %s\n", lib->tracks[i].artist);
        printf("Genre: %s\n", lib->tracks[i].genre);
        printf("Duration: %d seconds\n", lib->tracks[i].duration);
        printf("Year: %d\n\n", lib->tracks[i].year);
    }
}

// Main function to test the music library management system
int main() {
    Library lib;
    init_library(&lib);

    // Add some tracks to the library
    Track track1 = {"Bohemian Rhapsody", "Queen", "Rock", 355, 1975};
    Track track2 = {"Stairway to Heaven", "Led Zeppelin", "Rock", 530, 1971};
    Track track3 = {"Imagine", "John Lennon", "Pop", 180, 1971};
    add_track(&lib, track1);
    add_track(&lib, track2);
    add_track(&lib, track3);

    // Display all tracks in the library
    display_library(&lib);

    // Search for a track by title
    int index = search_by_title(&lib, "Bohemian Rhapsody");
    if (index!= -1) {
        printf("Found track by title: %s\n", lib.tracks[index].title);
    } else {
        printf("Track not found.\n");
    }

    // Search for a track by artist
    index = search_by_artist(&lib, "Queen");
    if (index!= -1) {
        printf("Found track by artist: %s\n", lib.tracks[index].artist);
    } else {
        printf("Track not found.\n");
    }

    // Search for a track by genre
    index = search_by_genre(&lib, "Rock");
    if (index!= -1) {
        printf("Found track by genre: %s\n", lib.tracks[index].genre);
    } else {
        printf("Track not found.\n");
    }

    return 0;
}
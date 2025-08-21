//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of songs in the library
#define MAX_SONGS 100

// Define the structure for a song
typedef struct {
    char title[50];
    char artist[50];
    int duration;
} Song;

// Declare the global song library
Song library[MAX_SONGS];

// Declare the number of songs in the library
int numSongs = 0;

// Function to add a song to the library
void addSong(Song song) {
    if (numSongs < MAX_SONGS) {
        for (int i = 0; i < numSongs; i++) {
            if (strcmp(song.title, library[i].title) == 0 && strcmp(song.artist, library[i].artist) == 0) {
                // Song already exists in the library
                return;
            }
        }
        library[numSongs] = song;
        numSongs++;
    } else {
        printf("Library is full.\n");
    }
}

// Function to search for a song in the library
bool searchSong(char* title, char* artist) {
    for (int i = 0; i < numSongs; i++) {
        if (strcmp(title, library[i].title) == 0 && strcmp(artist, library[i].artist) == 0) {
            return true;
        }
    }
    return false;
}

// Function to display all songs in the library
void displaySongs() {
    printf("Song Library:\n");
    for (int i = 0; i < numSongs; i++) {
        printf("%s - %s (%d seconds)\n", library[i].title, library[i].artist, library[i].duration);
    }
}

int main() {
    Song song1 = {"Bohemian Rhapsody", "Queen", 183};
    addSong(song1);

    Song song2 = {"Stairway to Heaven", "Led Zeppelin", 440};
    addSong(song2);

    Song song3 = {"Bohemian Rhapsody", "Queen", 183};
    addSong(song3);

    displaySongs();

    char title[50] = "Bohemian Rhapsody";
    char artist[50] = "Queen";
    if (searchSong(title, artist)) {
        printf("Song found!\n");
    } else {
        printf("Song not found.\n");
    }

    return 0;
}
//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of songs in the library
#define MAX_SONGS 1000

// Define the structure of each song
typedef struct {
    char title[100];
    char artist[100];
    int duration;
} Song;

// Declare global variables
int numSongs;
Song library[MAX_SONGS];

// Function to add a song to the library
void addSong(char* title, char* artist, int duration) {
    if (numSongs >= MAX_SONGS) {
        printf("Error: Library is full.\n");
        return;
    }

    strcpy(library[numSongs].title, title);
    strcpy(library[numSongs].artist, artist);
    library[numSongs].duration = duration;

    numSongs++;
}

// Function to search for a song by title
int searchSong(char* title) {
    int i;
    for (i = 0; i < numSongs; i++) {
        if (strcmp(library[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the library
void printLibrary() {
    int i;
    for (i = 0; i < numSongs; i++) {
        printf("%d. %s - %s (%d seconds)\n", i+1, library[i].title, library[i].artist, library[i].duration);
    }
}

// Example usage
int main() {
    addSong("Bohemian Rhapsody", "Queen", 345);
    addSong("Stairway to Heaven", "Led Zeppelin", 443);
    addSong("Imagine", "John Lennon", 189);

    printLibrary();

    int songIndex = searchSong("Bohemian Rhapsody");
    if (songIndex!= -1) {
        printf("Found %s at index %d\n", library[songIndex].title, songIndex);
    } else {
        printf("Song not found.\n");
    }

    return 0;
}
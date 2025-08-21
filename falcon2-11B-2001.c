//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define structures for storing information about songs
struct Song {
    char title[100];
    char artist[100];
    char album[100];
    int duration;
};

struct MusicLibrary {
    int numSongs;
    struct Song songs[100];
};

// Function to add a song to the library
void addSong(struct MusicLibrary* library, char* title, char* artist, char* album, int duration) {
    if (library->numSongs >= 100) {
        printf("Library is full. Cannot add more songs.\n");
        return;
    }

    strcpy(library->songs[library->numSongs].title, title);
    strcpy(library->songs[library->numSongs].artist, artist);
    strcpy(library->songs[library->numSongs].album, album);
    library->songs[library->numSongs].duration = duration;

    library->numSongs++;
}

// Function to remove a song from the library
void removeSong(struct MusicLibrary* library, int index) {
    if (index < 0 || index >= library->numSongs) {
        printf("Invalid index. Cannot remove song.\n");
        return;
    }

    for (int i = index; i < library->numSongs - 1; i++) {
        strcpy(library->songs[i].title, library->songs[i + 1].title);
        strcpy(library->songs[i].artist, library->songs[i + 1].artist);
        strcpy(library->songs[i].album, library->songs[i + 1].album);
        library->songs[i].duration = library->songs[i + 1].duration;
    }

    library->numSongs--;
}

// Function to print the library
void printLibrary(struct MusicLibrary* library) {
    printf("Library:\n");
    for (int i = 0; i < library->numSongs; i++) {
        printf("Song %d:\n", i + 1);
        printf("Title: %s\n", library->songs[i].title);
        printf("Artist: %s\n", library->songs[i].artist);
        printf("Album: %s\n", library->songs[i].album);
        printf("Duration: %d\n", library->songs[i].duration);
    }
}

int main() {
    struct MusicLibrary library;
    library.numSongs = 0;

    // Add some songs to the library
    addSong(&library, "Song 1", "Artist 1", "Album 1", 120);
    addSong(&library, "Song 2", "Artist 2", "Album 2", 150);
    addSong(&library, "Song 3", "Artist 3", "Album 3", 180);

    // Print the library
    printLibrary(&library);

    // Remove a song from the library
    removeSong(&library, 1);

    // Print the updated library
    printLibrary(&library);

    return 0;
}
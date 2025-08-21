//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: peaceful
/*
 * Music Library Management System
 * A peaceful style example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store information about a song
typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    float length;
} Song;

// Function to display a song's information
void displaySong(Song song) {
    printf("Title: %s\n", song.title);
    printf("Artist: %s\n", song.artist);
    printf("Album: %s\n", song.album);
    printf("Year: %d\n", song.year);
    printf("Length: %.2f\n", song.length);
    printf("\n");
}

// Function to search for a song by title
int searchByTitle(Song songs[], int numSongs, char *title) {
    for (int i = 0; i < numSongs; i++) {
        if (strcmp(songs[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for a song by artist
int searchByArtist(Song songs[], int numSongs, char *artist) {
    for (int i = 0; i < numSongs; i++) {
        if (strcmp(songs[i].artist, artist) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for a song by album
int searchByAlbum(Song songs[], int numSongs, char *album) {
    for (int i = 0; i < numSongs; i++) {
        if (strcmp(songs[i].album, album) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for a song by year
int searchByYear(Song songs[], int numSongs, int year) {
    for (int i = 0; i < numSongs; i++) {
        if (songs[i].year == year) {
            return i;
        }
    }
    return -1;
}

// Function to search for a song by length
int searchByLength(Song songs[], int numSongs, float length) {
    for (int i = 0; i < numSongs; i++) {
        if (songs[i].length == length) {
            return i;
        }
    }
    return -1;
}

// Main function
int main() {
    // Initialize the song array
    Song songs[50];

    // Add some songs to the array
    strcpy(songs[0].title, "Happy");
    strcpy(songs[0].artist, "Pharrell Williams");
    strcpy(songs[0].album, "Happy");
    songs[0].year = 2013;
    songs[0].length = 3.20;

    strcpy(songs[1].title, "Uptown Funk");
    strcpy(songs[1].artist, "Mark Ronson ft. Bruno Mars");
    strcpy(songs[1].album, "Uptown Special");
    songs[1].year = 2014;
    songs[1].length = 3.44;

    strcpy(songs[2].title, "Can't Stop the Feeling!");
    strcpy(songs[2].artist, "Justin Timberlake");
    strcpy(songs[2].album, "The 20/20 Experience");
    songs[2].year = 2011;
    songs[2].length = 3.41;

    // Search for a song by title
    int index = searchByTitle(songs, 3, "Happy");
    if (index != -1) {
        displaySong(songs[index]);
    }

    // Search for a song by artist
    index = searchByArtist(songs, 3, "Mark Ronson");
    if (index != -1) {
        displaySong(songs[index]);
    }

    // Search for a song by album
    index = searchByAlbum(songs, 3, "Uptown Special");
    if (index != -1) {
        displaySong(songs[index]);
    }

    // Search for a song by year
    index = searchByYear(songs, 3, 2014);
    if (index != -1) {
        displaySong(songs[index]);
    }

    // Search for a song by length
    index = searchByLength(songs, 3, 3.44);
    if (index != -1) {
        displaySong(songs[index]);
    }

    return 0;
}
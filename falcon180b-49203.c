//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

// Song structure definition
typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int genre;
} Song;

// Function to compare two songs based on title
int compareSongs(const void *a, const void *b) {
    Song songA = *((Song*)a);
    Song songB = *((Song*)b);

    return strcmp(songA.title, songB.title);
}

// Function to display all songs in the library
void displaySongs(Song songs[], int numSongs) {
    printf("Song Library:\n");
    for (int i = 0; i < numSongs; i++) {
        printf("%d. %s - %s (%d) - %s\n", i+1, songs[i].title, songs[i].artist, songs[i].year, songs[i].album);
    }
}

// Main function
int main() {
    Song songs[MAX_SONGS];
    int numSongs = 0;

    // Add some sample songs to the library
    strcpy(songs[numSongs].title, "Bohemian Rhapsody");
    strcpy(songs[numSongs].artist, "Queen");
    strcpy(songs[numSongs].album, "A Night at the Opera");
    songs[numSongs].year = 1975;
    songs[numSongs].genre = 1; // Rock
    numSongs++;

    strcpy(songs[numSongs].title, "Stairway to Heaven");
    strcpy(songs[numSongs].artist, "Led Zeppelin");
    strcpy(songs[numSongs].album, "Led Zeppelin IV");
    songs[numSongs].year = 1971;
    songs[numSongs].genre = 1; // Rock
    numSongs++;

    strcpy(songs[numSongs].title, "Thriller");
    strcpy(songs[numSongs].artist, "Michael Jackson");
    strcpy(songs[numSongs].album, "Thriller");
    songs[numSongs].year = 1982;
    songs[numSongs].genre = 2; // Pop
    numSongs++;

    // Sort the songs by title
    qsort(songs, numSongs, sizeof(Song), compareSongs);

    // Display all songs in the library
    displaySongs(songs, numSongs);

    return 0;
}
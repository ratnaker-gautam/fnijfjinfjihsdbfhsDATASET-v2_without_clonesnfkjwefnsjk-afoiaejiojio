//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char artist[50];
    char album[50];
    int year;
} Song;

// Function to create a new song
Song* createSong(char *name, char *artist, char *album, int year) {
    Song *song = malloc(sizeof(Song));
    strcpy(song->name, name);
    strcpy(song->artist, artist);
    strcpy(song->album, album);
    song->year = year;
    return song;
}

// Function to print a song
void printSong(Song *song) {
    printf("%s by %s from the album %s (%d)\n", song->name, song->artist, song->album, song->year);
}

// Function to compare two songs by name
int compareSongsByName(const void *a, const void *b) {
    Song *song1 = (Song *)a;
    Song *song2 = (Song *)b;
    return strcmp(song1->name, song2->name);
}

// Function to compare two songs by artist
int compareSongsByArtist(const void *a, const void *b) {
    Song *song1 = (Song *)a;
    Song *song2 = (Song *)b;
    return strcmp(song1->artist, song2->artist);
}

// Function to compare two songs by album
int compareSongsByAlbum(const void *a, const void *b) {
    Song *song1 = (Song *)a;
    Song *song2 = (Song *)b;
    return strcmp(song1->album, song2->album);
}

// Function to compare two songs by year
int compareSongsByYear(const void *a, const void *b) {
    Song *song1 = (Song *)a;
    Song *song2 = (Song *)b;
    return song1->year - song2->year;
}

// Main function
int main() {
    // Create an array of songs
    Song songs[] = {
        {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975},
        {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971},
        {"Hotel California", "Eagles", "Hotel California", 1976},
        {"Imagine", "John Lennon", "Imagine", 1971},
        {"Hey Jude", "The Beatles", "Hey Jude", 1968}
    };

    // Print the original array of songs
    printf("Original array of songs:\n");
    for (int i = 0; i < 5; i++) {
        printSong(&songs[i]);
    }

    // Sort the array of songs by name
    qsort(songs, 5, sizeof(Song), compareSongsByName);

    // Print the array of songs sorted by name
    printf("\nArray of songs sorted by name:\n");
    for (int i = 0; i < 5; i++) {
        printSong(&songs[i]);
    }

    // Sort the array of songs by artist
    qsort(songs, 5, sizeof(Song), compareSongsByArtist);

    // Print the array of songs sorted by artist
    printf("\nArray of songs sorted by artist:\n");
    for (int i = 0; i < 5; i++) {
        printSong(&songs[i]);
    }

    // Sort the array of songs by album
    qsort(songs, 5, sizeof(Song), compareSongsByAlbum);

    // Print the array of songs sorted by album
    printf("\nArray of songs sorted by album:\n");
    for (int i = 0; i < 5; i++) {
        printSong(&songs[i]);
    }

    // Sort the array of songs by year
    qsort(songs, 5, sizeof(Song), compareSongsByYear);

    // Print the array of songs sorted by year
    printf("\nArray of songs sorted by year:\n");
    for (int i = 0; i < 5; i++) {
        printSong(&songs[i]);
    }

    return 0;
}
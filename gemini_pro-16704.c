//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The star-crossed lovers
typedef struct {
    char *name;
    char *music;
} Lover;

// The music library
typedef struct {
    char *name;
    char *artist;
    int year;
} Song;

// The library of star-crossed lovers
Lover lovers[] = {
    {"Romeo", "I Want It That Way"},
    {"Juliet", "Hit Me With Your Best Shot"},
    {"Tybalt", "Forgot About Dre"},
    {"Mercutio", "Bohemian Rhapsody"},
    {"Nurse", "I Will Survive"}
};

// The music library
Song songs[] = {
    {"I Want It That Way", "Backstreet Boys", 1999},
    {"Hit Me With Your Best Shot", "Pat Benatar", 1980},
    {"Forgot About Dre", "Dr. Dre", 2000},
    {"Bohemian Rhapsody", "Queen", 1975},
    {"I Will Survive", "Gloria Gaynor", 1978}
};

// Prints the name of the lover and the song they are listening to
void printLover(Lover lover) {
    printf("%s is listening to %s\n", lover.name, lover.music);
}

// Prints the name of the song and the artist
void printSong(Song song) {
    printf("%s by %s\n", song.name, song.artist);
}

// Main function
int main() {
    // Set the music for each lover
    for (int i = 0; i < 5; i++) {
        lovers[i].music = songs[i].name;
    }

    // Print the name of each lover and the song they are listening to
    for (int i = 0; i < 5; i++) {
        printLover(lovers[i]);
    }

    return 0;
}
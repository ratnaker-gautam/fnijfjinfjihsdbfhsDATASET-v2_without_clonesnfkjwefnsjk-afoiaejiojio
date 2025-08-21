//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

// Song structure
typedef struct {
    char title[50];
    char artist[50];
    char genre[20];
    int duration;
} Song;

// Library structure
typedef struct {
    Song songs[MAX_SONGS];
    int num_songs;
} Library;

// Function to initialize a library
void init_library(Library* lib) {
    lib->num_songs = 0;
}

// Function to add a song to the library
void add_song(Library* lib, Song song) {
    if (lib->num_songs < MAX_SONGS) {
        lib->songs[lib->num_songs] = song;
        lib->num_songs++;
    } else {
        printf("Library is full. Cannot add more songs.\n");
    }
}

// Function to display all songs in the library
void display_songs(Library lib) {
    printf("Song\tArtist\tGenre\tDuration (seconds)\n");
    for (int i = 0; i < lib.num_songs; i++) {
        printf("%s\t%s\t%s\t%d\n", lib.songs[i].title, lib.songs[i].artist, lib.songs[i].genre, lib.songs[i].duration);
    }
}

// Main function
int main() {
    Library lib;
    init_library(&lib);

    Song song1 = {"Bohemian Rhapsody", "Queen", "Rock", 600};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Rock", 540};
    Song song3 = {"Thriller", "Michael Jackson", "Pop", 360};

    add_song(&lib, song1);
    add_song(&lib, song2);
    add_song(&lib, song3);

    display_songs(lib);

    return 0;
}
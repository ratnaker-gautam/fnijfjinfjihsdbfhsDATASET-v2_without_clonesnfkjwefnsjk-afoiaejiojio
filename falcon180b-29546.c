//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000
#define MAX_NAME_LENGTH 100
#define MAX_ARTIST_LENGTH 100
#define MAX_ALBUM_LENGTH 100
#define MAX_GENRE_LENGTH 50
#define MAX_YEAR_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    char year[MAX_YEAR_LENGTH];
    int duration;
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int numSongs;
} Library;

void initLibrary(Library* lib) {
    lib->numSongs = 0;
}

void addSong(Library* lib, Song song) {
    if (lib->numSongs >= MAX_SONGS) {
        printf("Error: Library is full.\n");
        return;
    }
    lib->songs[lib->numSongs++] = song;
}

void displaySong(Song song) {
    printf("Name: %s\n", song.name);
    printf("Artist: %s\n", song.artist);
    printf("Album: %s\n", song.album);
    printf("Genre: %s\n", song.genre);
    printf("Year: %s\n", song.year);
    printf("Duration: %d seconds\n", song.duration);
}

void displayLibrary(Library lib) {
    printf("Number of songs: %d\n", lib.numSongs);
    for (int i = 0; i < lib.numSongs; i++) {
        displaySong(lib.songs[i]);
    }
}

int main() {
    Library lib;
    initLibrary(&lib);

    Song song1;
    strcpy(song1.name, "Bohemian Rhapsody");
    strcpy(song1.artist, "Queen");
    strcpy(song1.album, "A Night at the Opera");
    strcpy(song1.genre, "Rock");
    strcpy(song1.year, "1975");
    song1.duration = 183;

    Song song2;
    strcpy(song2.name, "Stairway to Heaven");
    strcpy(song2.artist, "Led Zeppelin");
    strcpy(song2.album, "Led Zeppelin IV");
    strcpy(song2.genre, "Rock");
    strcpy(song2.year, "1971");
    song2.duration = 495;

    addSong(&lib, song1);
    addSong(&lib, song2);

    displayLibrary(lib);

    return 0;
}
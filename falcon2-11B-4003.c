//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_NAME_LEN 50
#define MAX_ARTIST_LEN 50
#define MAX_GENRE_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char genre[MAX_GENRE_LEN];
    int rating;
} Song;

typedef struct {
    Song songs[MAX_SIZE];
    int size;
} MusicLibrary;

void initialize_library(MusicLibrary *lib) {
    lib->size = 0;
}

void add_song(MusicLibrary *lib, Song *song) {
    if (lib->size == MAX_SIZE) {
        printf("Library is full!\n");
        return;
    }
    lib->songs[lib->size] = *song;
    lib->size++;
}

void print_library(MusicLibrary *lib) {
    for (int i = 0; i < lib->size; i++) {
        printf("Song: %s, Artist: %s, Genre: %s, Rating: %d\n", lib->songs[i].name, lib->songs[i].artist, lib->songs[i].genre, lib->songs[i].rating);
    }
}

int main() {
    MusicLibrary library;
    initialize_library(&library);

    Song song1;
    strcpy(song1.name, "Bohemian Rhapsody");
    strcpy(song1.artist, "Queen");
    strcpy(song1.genre, "Rock");
    song1.rating = 5;

    Song song2;
    strcpy(song2.name, "Imagine");
    strcpy(song2.artist, "John Lennon");
    strcpy(song2.genre, "Pop");
    song2.rating = 4;

    add_song(&library, &song1);
    add_song(&library, &song2);

    print_library(&library);

    return 0;
}
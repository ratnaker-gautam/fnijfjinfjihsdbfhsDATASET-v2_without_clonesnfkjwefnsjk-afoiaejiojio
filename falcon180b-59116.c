//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_SONGS 100

typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int duration;
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int num_songs;
} Library;

void init_library(Library* lib) {
    lib->num_songs = 0;
}

void add_song(Library* lib, Song song) {
    if (lib->num_songs >= MAX_SONGS) {
        printf("Library is full! Can't add more songs.\n");
        return;
    }
    lib->songs[lib->num_songs++] = song;
}

void print_song(Song song) {
    printf("Title: %s\n", song.title);
    printf("Artist: %s\n", song.artist);
    printf("Album: %s\n", song.album);
    printf("Year: %d\n", song.year);
    printf("Duration: %d seconds\n\n", song.duration);
}

void print_library(Library lib) {
    printf("Number of songs: %d\n", lib.num_songs);
    for (int i = 0; i < lib.num_songs; i++) {
        print_song(lib.songs[i]);
    }
}

int main() {
    Library lib;
    init_library(&lib);

    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 240};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 420};
    Song song3 = {"Imagine", "John Lennon", "Imagine", 1971, 180};

    add_song(&lib, song1);
    add_song(&lib, song2);
    add_song(&lib, song3);

    print_library(lib);

    return 0;
}
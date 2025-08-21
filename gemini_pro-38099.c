//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LEN 50

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_TITLE_LEN];
    int year;
} Song;

typedef struct {
    Song songs[100];
    int num_songs;
} Library;

void add_song(Library *library, Song song) {
    if (library->num_songs >= 100) {
        printf("Library is full!\n");
        return;
    }

    library->songs[library->num_songs++] = song;
}

void print_library(Library library) {
    for (int i = 0; i < library.num_songs; i++) {
        printf("%s - %s (%d)\n", library.songs[i].title, library.songs[i].artist, library.songs[i].year);
    }
}

int main() {
    Library library;
    library.num_songs = 0;

    Song song1 = {"Bohemian Rhapsody", "Queen", 1975};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", 1971};
    Song song3 = {"Imagine", "John Lennon", 1971};
    Song song4 = {"Hey Jude", "The Beatles", 1968};
    Song song5 = {"Like a Rolling Stone", "Bob Dylan", 1965};

    add_song(&library, song1);
    add_song(&library, song2);
    add_song(&library, song3);
    add_song(&library, song4);
    add_song(&library, song5);

    print_library(library);

    return 0;
}
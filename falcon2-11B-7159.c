//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char artist[50];
    char album[50];
    int year;
    char genre[50];
} Song;

typedef struct {
    Song songs[10];
    int num_songs;
} Library;

void init_library(Library *lib) {
    lib->num_songs = 0;
}

void add_song(Library *lib, char *artist, char *album, int year, char *genre) {
    Song new_song;
    strcpy(new_song.artist, artist);
    strcpy(new_song.album, album);
    new_song.year = year;
    strcpy(new_song.genre, genre);
    lib->songs[lib->num_songs++] = new_song;
}

void print_songs(Library *lib) {
    for (int i = 0; i < lib->num_songs; i++) {
        printf("%s - %s (%d) - %s\n", lib->songs[i].artist, lib->songs[i].album, lib->songs[i].year, lib->songs[i].genre);
    }
}

int main() {
    Library lib;
    init_library(&lib);

    add_song(&lib, "U2", "The Joshua Tree", 1987, "Rock");
    add_song(&lib, "Michael Jackson", "Thriller", 1982, "Pop");
    add_song(&lib, "Queen", "A Night at the Opera", 1975, "Rock");
    add_song(&lib, "Nirvana", "Nevermind", 1991, "Grunge");
    add_song(&lib, "The Beatles", "Abbey Road", 1969, "Rock");

    print_songs(&lib);

    return 0;
}
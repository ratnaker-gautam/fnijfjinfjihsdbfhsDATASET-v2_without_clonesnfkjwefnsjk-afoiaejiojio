//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 50

typedef struct {
    char title[50];
    char artist[50];
    int duration;
} Song;

typedef struct {
    char name[50];
    Song songs[MAX_SONGS];
    int num_songs;
} Artist;

typedef struct {
    Artist artists[MAX_ARTISTS];
    int num_artists;
} Library;

void add_song(Library *lib, char *title, char *artist, int duration) {
    if (lib->num_artists < MAX_ARTISTS) {
        int artist_idx = find_artist(lib, artist);
        if (artist_idx == -1) {
            artist_idx = lib->num_artists++;
            strcpy(lib->artists[artist_idx].name, artist);
            lib->artists[artist_idx].num_songs = 0;
        }
        if (lib->artists[artist_idx].num_songs < MAX_SONGS) {
            int song_idx = lib->artists[artist_idx].num_songs++;
            strcpy(lib->artists[artist_idx].songs[song_idx].title, title);
            lib->artists[artist_idx].songs[song_idx].duration = duration;
        }
    }
}

void remove_song(Library *lib, char *title, char *artist) {
    int artist_idx = find_artist(lib, artist);
    if (artist_idx != -1) {
        int song_idx = find_song(lib, title, artist);
        if (song_idx != -1) {
            for (int i = song_idx; i < lib->artists[artist_idx].num_songs - 1; i++) {
                lib->artists[artist_idx].songs[i] = lib->artists[artist_idx].songs[i + 1];
            }
            lib->artists[artist_idx].num_songs--;
        }
    }
}

int find_artist(Library *lib, char *artist) {
    for (int i = 0; i < lib->num_artists; i++) {
        if (strcmp(lib->artists[i].name, artist) == 0) {
            return i;
        }
    }
    return -1;
}

int find_song(Library *lib, char *title, char *artist) {
    int artist_idx = find_artist(lib, artist);
    if (artist_idx != -1) {
        for (int i = 0; i < lib->artists[artist_idx].num_songs; i++) {
            if (strcmp(lib->artists[artist_idx].songs[i].title, title) == 0) {
                return i;
            }
        }
    }
    return -1;
}

void print_library(Library *lib) {
    for (int i = 0; i < lib->num_artists; i++) {
        printf("%s:\n", lib->artists[i].name);
        for (int j = 0; j < lib->artists[i].num_songs; j++) {
            printf("\t%s (%d minutes)\n", lib->artists[i].songs[j].title, lib->artists[i].songs[j].duration);
        }
    }
}

int main() {
    Library lib = {0};

    add_song(&lib, "Song 1", "Artist 1", 3);
    add_song(&lib, "Song 2", "Artist 1", 4);
    add_song(&lib, "Song 3", "Artist 2", 5);
    add_song(&lib, "Song 4", "Artist 3", 6);

    print_library(&lib);

    remove_song(&lib, "Song 2", "Artist 1");

    print_library(&lib);

    return 0;
}
//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLES 100
#define MAX_ARTISTS 50
#define MAX_ALBUMS 20
#define MAX_TRACKS 15

typedef struct {
    char title[MAX_TITLES];
    char artist[MAX_ARTISTS];
    char album[MAX_ALBUMS];
    int tracks[MAX_TRACKS];
    int num_tracks;
} Song;

typedef struct {
    Song songs[MAX_TRACKS];
    int num_songs;
} Library;

void add_song(Library* lib, const char* title, const char* artist, const char* album, int track_num) {
    if (lib->num_songs < MAX_TRACKS) {
        strcpy(lib->songs[lib->num_songs].title, title);
        strcpy(lib->songs[lib->num_songs].artist, artist);
        strcpy(lib->songs[lib->num_songs].album, album);
        lib->songs[lib->num_songs].tracks[0] = track_num;
        lib->songs[lib->num_songs].num_tracks = 1;
        lib->num_songs++;
    } else {
        printf("Library is full.\n");
    }
}

void print_library(Library lib) {
    printf("Library:\n");
    for (int i = 0; i < lib.num_songs; i++) {
        printf("%s by %s from %s (Track %d)\n", lib.songs[i].title, lib.songs[i].artist, lib.songs[i].album, lib.songs[i].tracks[0] + 1);
    }
}

int main() {
    Library my_library;
    add_song(&my_library, "Peaceful Waters", "John Doe", "Oceanic Dreams", 1);
    add_song(&my_library, "Soft Rain", "Jane Doe", "Rainy Days", 2);
    add_song(&my_library, "Calm Breeze", "Mike Doe", "Summer Nights", 3);
    add_song(&my_library, "Quiet Moments", "Sara Doe", "Relaxation Time", 4);
    add_song(&my_library, "Tranquil Night", "Tom Doe", "Night Sky", 5);

    print_library(my_library);

    return 0;
}
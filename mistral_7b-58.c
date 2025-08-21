//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ARTISTS 100
#define MAX_ALBUMS 50
#define MAX_TRACKS 20

typedef struct {
    char name[50];
    int age;
} Artist;

typedef struct {
    char title[50];
    int release_year;
    Artist artist;
    char tracks[MAX_TRACKS][50];
} Album;

typedef struct {
    char name[50];
    Album album;
} Song;

typedef struct {
    Song songs[MAX_ALBUMS];
    int num_songs;
} Library;

void add_song(Library* library, const char* artist_name, int artist_age, const char* album_title, int release_year, const char* track_title) {
    if (library->num_songs >= MAX_ALBUMS) {
        printf("Music library is full.\n");
        return;
    }

    strcpy(library->songs[library->num_songs].album.title, album_title);
    library->songs[library->num_songs].album.release_year = release_year;

    strcpy(library->songs[library->num_songs].album.artist.name, artist_name);
    library->songs[library->num_songs].album.artist.age = artist_age;

    strcpy(library->songs[library->num_songs].album.tracks[0], track_title);
    library->num_songs++;
}

void print_library(const Library* library) {
    for (int i = 0; i < library->num_songs; i++) {
        printf("Artist: %s, Age: %d, Album: %s, Release Year: %d, Track: %s\n", library->songs[i].album.artist.name, library->songs[i].album.artist.age, library->songs[i].album.title, library->songs[i].album.release_year, library->songs[i].album.tracks[0]);
    }
}

int main() {
    Library my_library;
    my_library.num_songs = 0;

    add_song(&my_library, "Elvis Presley", 24, "Elvis Presley", 1956, "Heartbreak Hotel");
    add_song(&my_library, "The Beatles", 20, "Sgt. Pepper's Lonely Hearts Club Band", 1967, "With a Little Help from My Friends");

    printf("Initial library:\n");
    print_library(&my_library);

    return 0;
}
//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: single-threaded
/*
* Music Library Management System
* Single-threaded style
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 50
#define MAX_ALBUMS 100

typedef struct {
    char name[50];
    char artist[50];
    int year;
    int duration;
} Song;

typedef struct {
    char name[50];
    Song songs[MAX_SONGS];
    int num_songs;
} Album;

typedef struct {
    char name[50];
    Album albums[MAX_ALBUMS];
    int num_albums;
} Artist;

Artist artists[MAX_ARTISTS];
int num_artists = 0;

void add_artist(Artist artist) {
    artists[num_artists] = artist;
    num_artists++;
}

void add_album(Artist artist, Album album) {
    artist.albums[artist.num_albums] = album;
    artist.num_albums++;
}

void add_song(Artist artist, Album album, Song song) {
    album.songs[album.num_songs] = song;
    album.num_songs++;
}

void print_artist(Artist artist) {
    printf("Artist: %s\n", artist.name);
    for (int i = 0; i < artist.num_albums; i++) {
        printf("  Album: %s\n", artist.albums[i].name);
        for (int j = 0; j < artist.albums[i].num_songs; j++) {
            printf("    Song: %s\n", artist.albums[i].songs[j].name);
        }
    }
}

int main() {
    Artist artist1;
    strcpy(artist1.name, "John Doe");
    add_artist(artist1);

    Album album1;
    strcpy(album1.name, "My First Album");
    add_album(artist1, album1);

    Song song1;
    strcpy(song1.name, "Song 1");
    add_song(artist1, album1, song1);

    Song song2;
    strcpy(song2.name, "Song 2");
    add_song(artist1, album1, song2);

    Song song3;
    strcpy(song3.name, "Song 3");
    add_song(artist1, album1, song3);

    print_artist(artist1);

    return 0;
}
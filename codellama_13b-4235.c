//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 100
#define MAX_ALBUMS 100

typedef struct {
    char name[50];
    char artist[50];
    int year;
    float rating;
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

typedef struct {
    Artist artists[MAX_ARTISTS];
    int num_artists;
} MusicLibrary;

void add_song_to_album(Song song, Album *album) {
    album->songs[album->num_songs++] = song;
}

void add_album_to_artist(Album album, Artist *artist) {
    artist->albums[artist->num_albums++] = album;
}

void add_artist_to_library(Artist artist, MusicLibrary *library) {
    library->artists[library->num_artists++] = artist;
}

void print_library(MusicLibrary library) {
    printf("Music Library\n");
    for (int i = 0; i < library.num_artists; i++) {
        printf("\tArtist %d: %s\n", i, library.artists[i].name);
        for (int j = 0; j < library.artists[i].num_albums; j++) {
            printf("\t\tAlbum %d: %s\n", j, library.artists[i].albums[j].name);
            for (int k = 0; k < library.artists[i].albums[j].num_songs; k++) {
                printf("\t\t\tSong %d: %s\n", k, library.artists[i].albums[j].songs[k].name);
            }
        }
    }
}

int main() {
    MusicLibrary library;
    library.num_artists = 0;

    Artist artist1;
    strcpy(artist1.name, "The Beatles");
    artist1.num_albums = 0;

    Album album1;
    strcpy(album1.name, "Abbey Road");
    album1.num_songs = 0;

    Song song1;
    strcpy(song1.name, "Come Together");
    strcpy(song1.artist, "The Beatles");
    song1.year = 1969;
    song1.rating = 4.5;

    add_song_to_album(song1, &album1);
    add_album_to_artist(album1, &artist1);
    add_artist_to_library(artist1, &library);

    print_library(library);

    return 0;
}
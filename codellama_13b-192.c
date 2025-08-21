//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: accurate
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

void print_song(Song song) {
    printf("Name: %s\n", song.name);
    printf("Artist: %s\n", song.artist);
    printf("Year: %d\n", song.year);
    printf("Rating: %f\n", song.rating);
}

void print_album(Album album) {
    printf("Name: %s\n", album.name);
    for (int i = 0; i < album.num_songs; i++) {
        print_song(album.songs[i]);
    }
}

void print_artist(Artist artist) {
    printf("Name: %s\n", artist.name);
    for (int i = 0; i < artist.num_albums; i++) {
        print_album(artist.albums[i]);
    }
}

void print_library(MusicLibrary library) {
    for (int i = 0; i < library.num_artists; i++) {
        print_artist(library.artists[i]);
    }
}

int main() {
    MusicLibrary library;
    library.num_artists = 0;

    // Add some artists to the library
    Artist artist1;
    strcpy(artist1.name, "Artist 1");
    artist1.num_albums = 0;
    library.artists[library.num_artists++] = artist1;

    Artist artist2;
    strcpy(artist2.name, "Artist 2");
    artist2.num_albums = 0;
    library.artists[library.num_artists++] = artist2;

    // Add some albums to the library
    Album album1;
    strcpy(album1.name, "Album 1");
    album1.num_songs = 0;
    artist1.albums[artist1.num_albums++] = album1;

    Album album2;
    strcpy(album2.name, "Album 2");
    album2.num_songs = 0;
    artist2.albums[artist2.num_albums++] = album2;

    // Add some songs to the library
    Song song1;
    strcpy(song1.name, "Song 1");
    strcpy(song1.artist, "Artist 1");
    song1.year = 2022;
    song1.rating = 4.5;
    album1.songs[album1.num_songs++] = song1;

    Song song2;
    strcpy(song2.name, "Song 2");
    strcpy(song2.artist, "Artist 2");
    song2.year = 2021;
    song2.rating = 4.0;
    album2.songs[album2.num_songs++] = song2;

    // Print the library
    print_library(library);

    return 0;
}
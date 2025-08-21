//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: sophisticated
/*
 * C Music Library Management System Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures
typedef struct {
    char name[50];
    char artist[50];
    int year;
    float rating;
} Song;

typedef struct {
    char name[50];
    Song songs[100];
    int num_songs;
} Album;

typedef struct {
    char name[50];
    Album albums[100];
    int num_albums;
} Artist;

// Functions
void print_song(Song song) {
    printf("Song: %s\n", song.name);
    printf("Artist: %s\n", song.artist);
    printf("Year: %d\n", song.year);
    printf("Rating: %f\n", song.rating);
    printf("\n");
}

void print_album(Album album) {
    printf("Album: %s\n", album.name);
    for (int i = 0; i < album.num_songs; i++) {
        print_song(album.songs[i]);
    }
    printf("\n");
}

void print_artist(Artist artist) {
    printf("Artist: %s\n", artist.name);
    for (int i = 0; i < artist.num_albums; i++) {
        print_album(artist.albums[i]);
    }
    printf("\n");
}

void add_song(Song *song, char *name, char *artist, int year, float rating) {
    strcpy(song->name, name);
    strcpy(song->artist, artist);
    song->year = year;
    song->rating = rating;
}

void add_album(Album *album, char *name) {
    strcpy(album->name, name);
    album->num_songs = 0;
}

void add_artist(Artist *artist, char *name) {
    strcpy(artist->name, name);
    artist->num_albums = 0;
}

void add_song_to_album(Album *album, Song song) {
    album->songs[album->num_songs] = song;
    album->num_songs++;
}

void add_album_to_artist(Artist *artist, Album album) {
    artist->albums[artist->num_albums] = album;
    artist->num_albums++;
}

int main() {
    // Create an artist, album, and song
    Artist artist;
    add_artist(&artist, "John Mayer");

    Album album;
    add_album(&album, "Continuum");

    Song song;
    add_song(&song, "Why Georgia", "John Mayer", 2009, 4.5);

    // Add the song to the album
    add_song_to_album(&album, song);

    // Add the album to the artist
    add_album_to_artist(&artist, album);

    // Print the artist, album, and song
    print_artist(artist);

    return 0;
}
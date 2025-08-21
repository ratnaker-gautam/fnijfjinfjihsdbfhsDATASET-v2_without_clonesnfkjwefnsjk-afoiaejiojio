//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ALBUMS 50

// Define the structure of a song
typedef struct {
    char title[100];
    char artist[100];
    int duration;
    int album_id;
} Song;

// Define the structure of an album
typedef struct {
    char title[100];
    int num_songs;
    Song songs[MAX_SONGS];
} Album;

// Function to add a song to an album
void add_song(Album* album, Song song) {
    album->num_songs++;
    album->songs[album->num_songs - 1] = song;
}

// Function to play a song
void play_song(Song song) {
    printf("Playing %s by %s (%d seconds)\n", song.title, song.artist, song.duration);
}

// Function to play an album
void play_album(Album album) {
    for (int i = 0; i < album.num_songs; i++) {
        play_song(album.songs[i]);
    }
}

// Main function of the program
int main() {
    // Initialize the albums
    Album albums[MAX_ALBUMS];
    int num_albums = 0;

    // Add some albums
    albums[num_albums] = (Album) {
       .title = "Thriller",
       .num_songs = 0
    };
    num_albums++;

    albums[num_albums] = (Album) {
       .title = "Bad",
       .num_songs = 0
    };
    num_albums++;

    // Add some songs to the albums
    Song song1 = {
       .title = "Beat It",
       .artist = "Michael Jackson",
       .duration = 200,
       .album_id = 0
    };
    add_song(&albums[0], song1);

    Song song2 = {
       .title = "Billie Jean",
       .artist = "Michael Jackson",
       .duration = 180,
       .album_id = 0
    };
    add_song(&albums[0], song2);

    Song song3 = {
       .title = "Smooth Criminal",
       .artist = "Michael Jackson",
       .duration = 210,
       .album_id = 1
    };
    add_song(&albums[1], song3);

    // Play some albums
    play_album(albums[0]);
    play_album(albums[1]);

    return 0;
}
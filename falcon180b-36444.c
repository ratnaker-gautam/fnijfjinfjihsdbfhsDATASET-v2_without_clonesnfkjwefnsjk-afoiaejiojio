//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 100
#define MAX_ALBUM_LENGTH 100
#define MAX_GENRE_LENGTH 50
#define MAX_TRACK_NUMBER 3

struct track {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int track_number;
};

struct playlist {
    char name[MAX_TITLE_LENGTH];
    int num_tracks;
    struct track tracks[MAX_TRACK_NUMBER];
};

void print_playlist(struct playlist playlist) {
    printf("Playlist: %s\n", playlist.name);
    printf("Number of tracks: %d\n", playlist.num_tracks);
    for (int i = 0; i < playlist.num_tracks; i++) {
        printf("Track %d:\n", i + 1);
        printf("Title: %s\n", playlist.tracks[i].title);
        printf("Artist: %s\n", playlist.tracks[i].artist);
        printf("Album: %s\n", playlist.tracks[i].album);
        printf("Genre: %s\n", playlist.tracks[i].genre);
        printf("Track number: %d\n", playlist.tracks[i].track_number);
        printf("\n");
    }
}

int main() {
    struct playlist my_playlist;
    strcpy(my_playlist.name, "My Playlist");

    my_playlist.num_tracks = 2;

    strcpy(my_playlist.tracks[0].title, "Song 1");
    strcpy(my_playlist.tracks[0].artist, "Artist 1");
    strcpy(my_playlist.tracks[0].album, "Album 1");
    strcpy(my_playlist.tracks[0].genre, "Genre 1");
    my_playlist.tracks[0].track_number = 1;

    strcpy(my_playlist.tracks[1].title, "Song 2");
    strcpy(my_playlist.tracks[1].artist, "Artist 2");
    strcpy(my_playlist.tracks[1].album, "Album 2");
    strcpy(my_playlist.tracks[1].genre, "Genre 2");
    my_playlist.tracks[1].track_number = 2;

    print_playlist(my_playlist);

    return 0;
}
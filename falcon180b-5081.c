//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[100];
    char artist[100];
    char genre[50];
    int duration;
} Song;

typedef struct {
    Song *songs;
    int num_songs;
    int max_songs;
} Playlist;

void add_song(Playlist *playlist, Song song) {
    if (playlist->num_songs == playlist->max_songs) {
        printf("Error: Playlist is full.\n");
        return;
    }
    playlist->songs[playlist->num_songs] = song;
    playlist->num_songs++;
}

void remove_song(Playlist *playlist, int index) {
    if (index >= playlist->num_songs) {
        printf("Error: Song not found in playlist.\n");
        return;
    }
    for (int i = index; i < playlist->num_songs - 1; i++) {
        playlist->songs[i] = playlist->songs[i + 1];
    }
    playlist->num_songs--;
}

void display_playlist(Playlist playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist.num_songs; i++) {
        printf("Song %d:\nTitle: %s\nArtist: %s\nGenre: %s\nDuration: %d seconds\n\n", i + 1, playlist.songs[i].title, playlist.songs[i].artist, playlist.songs[i].genre, playlist.songs[i].duration);
    }
}

int main() {
    Playlist playlist1;
    playlist1.max_songs = 10;
    playlist1.num_songs = 0;
    playlist1.songs = (Song *)malloc(10 * sizeof(Song));

    Song song1;
    strcpy(song1.title, "Bohemian Rhapsody");
    strcpy(song1.artist, "Queen");
    strcpy(song1.genre, "Rock");
    song1.duration = 180;
    add_song(&playlist1, song1);

    Song song2;
    strcpy(song2.title, "Stairway to Heaven");
    strcpy(song2.artist, "Led Zeppelin");
    strcpy(song2.genre, "Rock");
    song2.duration = 300;
    add_song(&playlist1, song2);

    display_playlist(playlist1);

    remove_song(&playlist1, 0);
    display_playlist(playlist1);

    return 0;
}
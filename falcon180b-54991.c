//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_PLAYLISTS 10

typedef struct {
    char title[100];
    char artist[100];
    int duration;
} Song;

typedef struct {
    char name[50];
    int num_songs;
    Song songs[MAX_SONGS];
} Playlist;

void init_song(Song* song, char* title, char* artist, int duration) {
    strcpy(song->title, title);
    strcpy(song->artist, artist);
    song->duration = duration;
}

void print_song(Song song) {
    printf("%s - %s (%d seconds)\n", song.title, song.artist, song.duration);
}

void init_playlist(Playlist* playlist, char* name) {
    strcpy(playlist->name, name);
    playlist->num_songs = 0;
}

void add_song_to_playlist(Playlist* playlist, Song song) {
    if (playlist->num_songs >= MAX_SONGS) {
        printf("Playlist is full.\n");
        return;
    }

    playlist->songs[playlist->num_songs] = song;
    playlist->num_songs++;
}

void print_playlist(Playlist playlist) {
    printf("Playlist: %s\n", playlist.name);
    for (int i = 0; i < playlist.num_songs; i++) {
        print_song(playlist.songs[i]);
    }
}

void main() {
    Song song1, song2, song3;
    init_song(&song1, "Song 1", "Artist 1", 120);
    init_song(&song2, "Song 2", "Artist 2", 150);
    init_song(&song3, "Song 3", "Artist 3", 180);

    Playlist playlist1, playlist2;
    init_playlist(&playlist1, "Playlist 1");
    init_playlist(&playlist2, "Playlist 2");

    add_song_to_playlist(&playlist1, song1);
    add_song_to_playlist(&playlist1, song2);
    add_song_to_playlist(&playlist1, song3);

    print_playlist(playlist1);
}
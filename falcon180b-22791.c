//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int length;
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int numSongs;
} Playlist;

void addSong(Playlist* playlist, Song song) {
    if (playlist->numSongs >= MAX_SONGS) {
        printf("Playlist is full.\n");
        return;
    }
    playlist->songs[playlist->numSongs++] = song;
}

void removeSong(Playlist* playlist, int index) {
    if (index < 0 || index >= playlist->numSongs) {
        printf("Invalid song index.\n");
        return;
    }
    for (int i = index; i < playlist->numSongs - 1; i++) {
        playlist->songs[i] = playlist->songs[i + 1];
    }
    playlist->numSongs--;
}

void displayPlaylist(Playlist* playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist->numSongs; i++) {
        printf("%d. %s - %s (%s)\n", i + 1, playlist->songs[i].title, playlist->songs[i].artist, playlist->songs[i].album);
    }
}

int main() {
    Playlist playlist;
    playlist.numSongs = 0;

    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 6};
    addSong(&playlist, song1);

    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 8};
    addSong(&playlist, song2);

    displayPlaylist(&playlist);

    removeSong(&playlist, 0);
    displayPlaylist(&playlist);

    return 0;
}
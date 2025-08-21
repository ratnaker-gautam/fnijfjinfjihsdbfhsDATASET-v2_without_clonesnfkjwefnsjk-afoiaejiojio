//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_TITLE_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100
#define MAX_GENRE_LEN 50

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
    char genre[MAX_GENRE_LEN];
    int duration;
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int numSongs;
} Playlist;

void printSong(Song *song) {
    printf("Title: %s\n", song->title);
    printf("Artist: %s\n", song->artist);
    printf("Album: %s\n", song->album);
    printf("Genre: %s\n", song->genre);
    printf("Duration: %d\n", song->duration);
}

void printPlaylist(Playlist *playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist->numSongs; i++) {
        printSong(&playlist->songs[i]);
    }
}

void addSong(Playlist *playlist, Song *song) {
    if (playlist->numSongs >= MAX_SONGS) {
        printf("Playlist is full!\n");
        return;
    }
    playlist->songs[playlist->numSongs] = *song;
    playlist->numSongs++;
}

void removeSong(Playlist *playlist, int index) {
    if (index >= playlist->numSongs || index < 0) {
        printf("Invalid song index!\n");
        return;
    }
    for (int i = index; i < playlist->numSongs - 1; i++) {
        playlist->songs[i] = playlist->songs[i+1];
    }
    playlist->numSongs--;
}

int main() {
    Song song1 = {"Song 1", "Artist 1", "Album 1", "Genre 1", 200};
    Song song2 = {"Song 2", "Artist 2", "Album 2", "Genre 2", 300};
    Song song3 = {"Song 3", "Artist 3", "Album 3", "Genre 3", 150};
    Song song4 = {"Song 4", "Artist 4", "Album 4", "Genre 4", 250};

    Playlist playlist1;
    playlist1.numSongs = 0;
    addSong(&playlist1, &song1);
    addSong(&playlist1, &song2);
    addSong(&playlist1, &song3);
    printPlaylist(&playlist1);

    removeSong(&playlist1, 1);
    printPlaylist(&playlist1);

    return 0;
}
//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 50
#define MAX_ALBUMS 50
#define MAX_PLAYLISTS 50
#define MAX_GENRES 50

typedef struct {
    char title[100];
    char artist[50];
    char album[50];
    char genre[50];
} Song;

typedef struct {
    char name[50];
} Artist;

typedef struct {
    char name[50];
} Album;

typedef struct {
    char name[50];
} Genre;

typedef struct {
    Song songs[MAX_SONGS];
    int numSongs;
} Playlist;

void initPlaylist(Playlist *playlist) {
    playlist->numSongs = 0;
}

void addSongToPlaylist(Playlist *playlist, Song song) {
    if (playlist->numSongs >= MAX_SONGS) {
        printf("Playlist is full!\n");
        return;
    }
    playlist->songs[playlist->numSongs++] = song;
}

void printPlaylist(Playlist playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist.numSongs; i++) {
        printf("%s by %s on %s (%s)\n", playlist.songs[i].title, playlist.songs[i].artist, playlist.songs[i].album, playlist.songs[i].genre);
    }
}

int main() {
    Song songs[MAX_SONGS];
    Artist artists[MAX_ARTISTS];
    Album albums[MAX_ALBUMS];
    Genre genres[MAX_GENRES];
    Playlist playlists[MAX_PLAYLISTS];

    initPlaylist(&playlists[0]);
    initPlaylist(&playlists[1]);

    addSongToPlaylist(&playlists[0], (Song) {"Bohemian Rhapsody", "Queen", "A Night at the Opera", "Rock"});
    addSongToPlaylist(&playlists[0], (Song) {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", "Rock"});
    addSongToPlaylist(&playlists[0], (Song) {"Smells Like Teen Spirit", "Nirvana", "Nevermind", "Grunge"});

    addSongToPlaylist(&playlists[1], (Song) {"Billie Jean", "Michael Jackson", "Thriller", "Pop"});
    addSongToPlaylist(&playlists[1], (Song) {"Like a Prayer", "Madonna", "Like a Prayer", "Pop"});
    addSongToPlaylist(&playlists[1], (Song) {"Beat It", "Michael Jackson", "Thriller", "Pop"});

    printPlaylist(playlists[0]);
    printPlaylist(playlists[1]);

    return 0;
}
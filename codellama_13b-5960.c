//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 100
#define MAX_ALBUM_LENGTH 100
#define MAX_GENRE_LENGTH 50
#define MAX_PLAYLIST_LENGTH 100
#define MAX_SONGS 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int year;
    float duration;
} Song;

typedef struct {
    char name[MAX_PLAYLIST_LENGTH];
    Song songs[MAX_SONGS];
    int num_songs;
} Playlist;

void add_song(Playlist *playlist, Song song) {
    playlist->songs[playlist->num_songs++] = song;
}

void print_playlist(Playlist playlist) {
    for (int i = 0; i < playlist.num_songs; i++) {
        Song song = playlist.songs[i];
        printf("%s by %s (%s) - %s (%d)\n", song.title, song.artist, song.album, song.genre, song.year);
    }
}

int main() {
    Playlist playlist;
    strcpy(playlist.name, "My Favorite Songs");
    playlist.num_songs = 0;

    Song song1 = {"Happy", "The Beatles", "Sgt. Pepper's Lonely Hearts Club Band", "Rock", 1967, 3.23};
    Song song2 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", "Rock", 1975, 5.55};
    Song song3 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", "Rock", 1971, 8.03};

    add_song(&playlist, song1);
    add_song(&playlist, song2);
    add_song(&playlist, song3);

    print_playlist(playlist);

    return 0;
}
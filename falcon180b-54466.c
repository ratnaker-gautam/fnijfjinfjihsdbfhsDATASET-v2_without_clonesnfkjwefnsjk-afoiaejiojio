//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100
#define MAX_GENRE_LEN 20
#define MAX_TRACK_NUM 10
#define MAX_YEAR 4
#define MAX_FILE_PATH 200

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
    char genre[MAX_GENRE_LEN];
    char file_path[MAX_FILE_PATH];
    char track_num[MAX_TRACK_NUM];
    char year[MAX_YEAR];
} Song;

typedef struct {
    Song songs[100];
    int num_songs;
} Playlist;

void add_song(Playlist* playlist, Song* song) {
    playlist->songs[playlist->num_songs++] = *song;
}

void remove_song(Playlist* playlist, int index) {
    memmove(&(playlist->songs[index]), &(playlist->songs[index + 1]),
            (playlist->num_songs - index - 1) * sizeof(Song));
    playlist->num_songs--;
}

void print_playlist(Playlist* playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist->num_songs; i++) {
        printf("%d. %s - %s\n", i + 1, playlist->songs[i].title, playlist->songs[i].artist);
    }
}

int main() {
    Song song1 = {"Romeo and Juliet", "The Killers", "Sawdust", "Indie Rock", "C:\\Music\\Sawdust\\Romeo and Juliet.mp3", "3", "2007"};
    Song song2 = {"Love Story", "Taylor Swift", "Fearless", "Country", "C:\\Music\\Fearless\\Love Story.mp3", "5", "2008"};
    Song song3 = {"All Too Well", "Taylor Swift", "Red", "Pop", "C:\\Music\\Red\\All Too Well.mp3", "6", "2012"};
    Playlist playlist = {song1, song2, song3, 3};
    print_playlist(&playlist);
    remove_song(&playlist, 1);
    print_playlist(&playlist);
    return 0;
}
//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_PLAYLISTS 10
#define MAX_PLAYLIST_SIZE 50
#define MAX_PLAYLIST_NAME 50

typedef struct {
    char title[MAX_SONGS][MAX_PLAYLIST_NAME];
    char artist[MAX_SONGS][MAX_PLAYLIST_NAME];
    int duration[MAX_SONGS];
    int num_songs;
} Playlist;

void init_playlist(Playlist *playlist) {
    for (int i = 0; i < MAX_PLAYLIST_SIZE; i++) {
        playlist->title[i][0] = '\0';
        playlist->artist[i][0] = '\0';
        playlist->duration[i] = 0;
    }
    playlist->num_songs = 0;
}

void add_song(Playlist *playlist, int index, char *title, char *artist, int duration) {
    strcpy(playlist->title[index], title);
    strcpy(playlist->artist[index], artist);
    playlist->duration[index] = duration;
    playlist->num_songs++;
}

void print_playlist(Playlist *playlist) {
    for (int i = 0; i < playlist->num_songs; i++) {
        printf("%s - %s (%d)\n", playlist->title[i], playlist->artist[i], playlist->duration[i]);
    }
}

int main() {
    Playlist my_playlist;
    init_playlist(&my_playlist);

    add_song(&my_playlist, 0, "Bohemian Rhapsody", "Queen", 243);
    add_song(&my_playlist, 1, "Stairway to Heaven", "Led Zeppelin", 439);
    add_song(&my_playlist, 2, "Imagine", "John Lennon", 210);

    print_playlist(&my_playlist);

    return 0;
}
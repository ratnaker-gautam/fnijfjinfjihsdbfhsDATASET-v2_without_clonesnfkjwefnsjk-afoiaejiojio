//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

typedef struct song_t {
    char title[50];
    char artist[50];
    char album[50];
    int duration;
} Song;

typedef struct playlist_t {
    Song songs[MAX_SONGS];
    int num_songs;
} Playlist;

void add_song(Playlist* playlist, Song song) {
    if (playlist->num_songs >= MAX_SONGS) {
        printf("Error: Playlist is full.\n");
        return;
    }
    playlist->songs[playlist->num_songs++] = song;
}

void remove_song(Playlist* playlist, int index) {
    if (index >= 0 && index < playlist->num_songs) {
        playlist->num_songs--;
        for (int i = index; i < playlist->num_songs; i++) {
            playlist->songs[i] = playlist->songs[i+1];
        }
    } else {
        printf("Error: Invalid song index.\n");
    }
}

void print_playlist(Playlist* playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist->num_songs; i++) {
        printf("%d. %s - %s (%d)\n", i+1, playlist->songs[i].title, playlist->songs[i].artist, playlist->songs[i].duration);
    }
}

int main() {
    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 6};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 8};
    Song song3 = {"Hotel California", "Eagles", "Hotel California", 7};

    Playlist playlist;
    playlist.num_songs = 0;

    add_song(&playlist, song1);
    add_song(&playlist, song2);
    add_song(&playlist, song3);

    print_playlist(&playlist);

    remove_song(&playlist, 1);

    print_playlist(&playlist);

    return 0;
}
//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

struct Song {
    char title[50];
    char artist[50];
    int duration;
};

struct Playlist {
    char name[50];
    int num_songs;
    struct Song songs[MAX_SONGS];
};

void print_song(struct Song song) {
    printf("Title: %s\nArtist: %s\nDuration: %d seconds\n", song.title, song.artist, song.duration);
}

void add_song(struct Playlist *playlist, char *title, char *artist, int duration) {
    if (playlist->num_songs >= MAX_SONGS) {
        printf("Playlist is full.\n");
        return;
    }

    strcpy(playlist->songs[playlist->num_songs].title, title);
    strcpy(playlist->songs[playlist->num_songs].artist, artist);
    playlist->songs[playlist->num_songs].duration = duration;
    playlist->num_songs++;
}

void remove_song(struct Playlist *playlist, int index) {
    if (index >= playlist->num_songs) {
        printf("Index out of bounds.\n");
        return;
    }

    playlist->num_songs--;
    for (int i = index; i < playlist->num_songs; i++) {
        strcpy(playlist->songs[i].title, playlist->songs[i+1].title);
        strcpy(playlist->songs[i].artist, playlist->songs[i+1].artist);
        playlist->songs[i].duration = playlist->songs[i+1].duration;
    }
}

void print_playlist(struct Playlist playlist) {
    printf("Playlist Name: %s\n", playlist.name);
    printf("Number of Songs: %d\n", playlist.num_songs);
    for (int i = 0; i < playlist.num_songs; i++) {
        print_song(playlist.songs[i]);
    }
}

int main() {
    struct Playlist playlist;

    strcpy(playlist.name, "My Awesome Playlist");
    playlist.num_songs = 0;

    add_song(&playlist, "Bohemian Rhapsody", "Queen", 240);
    add_song(&playlist, "Stairway to Heaven", "Led Zeppelin", 540);
    add_song(&playlist, "Imagine", "John Lennon", 180);

    print_playlist(playlist);

    remove_song(&playlist, 1);

    print_playlist(playlist);

    return 0;
}
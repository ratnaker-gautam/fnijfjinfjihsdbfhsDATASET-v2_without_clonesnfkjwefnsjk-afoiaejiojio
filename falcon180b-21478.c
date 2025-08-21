//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int duration;
    int genre;
} Song;

typedef struct {
    Song songs[MAX_SIZE];
    int num_songs;
} Playlist;

void print_song(Song song) {
    printf("Name: %s\nDuration: %d\nGenre: %d\n", song.name, song.duration, song.genre);
}

void add_song(Playlist *playlist, Song song) {
    if (playlist->num_songs >= MAX_SIZE) {
        printf("Error: Playlist is full.\n");
        return;
    }
    strcpy(playlist->songs[playlist->num_songs].name, song.name);
    playlist->songs[playlist->num_songs].duration = song.duration;
    playlist->songs[playlist->num_songs].genre = song.genre;
    playlist->num_songs++;
}

void remove_song(Playlist *playlist, int index) {
    if (index >= 0 && index < playlist->num_songs) {
        playlist->num_songs--;
        for (int i = index; i < playlist->num_songs; i++) {
            strcpy(playlist->songs[i].name, playlist->songs[i+1].name);
            playlist->songs[i].duration = playlist->songs[i+1].duration;
            playlist->songs[i].genre = playlist->songs[i+1].genre;
        }
    } else {
        printf("Error: Invalid index.\n");
    }
}

void print_playlist(Playlist playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist.num_songs; i++) {
        print_song(playlist.songs[i]);
    }
}

int main() {
    Playlist playlist;
    playlist.num_songs = 0;

    Song song1 = {"Bohemian Rhapsody", 6, 4};
    Song song2 = {"Stairway to Heaven", 8, 3};
    Song song3 = {"Imagine", 3, 2};

    add_song(&playlist, song1);
    add_song(&playlist, song2);
    add_song(&playlist, song3);

    print_playlist(playlist);

    remove_song(&playlist, 1);

    print_playlist(playlist);

    return 0;
}
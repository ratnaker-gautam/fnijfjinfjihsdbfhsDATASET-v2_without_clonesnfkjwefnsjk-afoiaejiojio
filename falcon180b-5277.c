//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_SONGS 100

typedef struct {
    char name[MAX_SIZE];
    char artist[MAX_SIZE];
    char album[MAX_SIZE];
    int duration;
    int year;
    int genre;
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int num_songs;
} Playlist;

void add_song(Playlist *playlist, Song song) {
    if (playlist->num_songs == MAX_SONGS) {
        printf("Error: Playlist is full.\n");
        return;
    }
    playlist->songs[playlist->num_songs] = song;
    playlist->num_songs++;
}

void remove_song(Playlist *playlist, int index) {
    if (index >= playlist->num_songs || index < 0) {
        printf("Error: Invalid song index.\n");
        return;
    }
    playlist->num_songs--;
    for (int i = index; i < playlist->num_songs; i++) {
        playlist->songs[i] = playlist->songs[i + 1];
    }
}

void search_song(Playlist playlist, char *query) {
    for (int i = 0; i < playlist.num_songs; i++) {
        if (strstr(playlist.songs[i].name, query) ||
            strstr(playlist.songs[i].artist, query) ||
            strstr(playlist.songs[i].album, query)) {
            printf("%s - %s (%d)\n", playlist.songs[i].name, playlist.songs[i].artist, playlist.songs[i].duration);
        }
    }
}

int main() {
    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 6, 1975, 5};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 8, 1971, 4};
    Song song3 = {"Hotel California", "Eagles", "Hotel California", 6, 1976, 2};
    Song song4 = {"Smells Like Teen Spirit", "Nirvana", "Nevermind", 5, 1991, 6};
    Song song5 = {"Imagine", "John Lennon", "Imagine", 3, 1971, 1};

    Playlist playlist = {{{0}}, 0};

    add_song(&playlist, song1);
    add_song(&playlist, song2);
    add_song(&playlist, song3);
    add_song(&playlist, song4);
    add_song(&playlist, song5);

    search_song(playlist, "Queen");

    remove_song(&playlist, 3);

    return 0;
}
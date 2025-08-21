//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

struct Song {
    char title[100];
    char artist[100];
    int duration;
};

struct Playlist {
    int num_songs;
    struct Song songs[MAX_SONGS];
};

void add_song(struct Playlist* playlist, char* title, char* artist, int duration) {
    int i;
    for (i = 0; i < playlist->num_songs; i++) {
        if (strcmp(playlist->songs[i].title, title) == 0) {
            printf("Song already exists in playlist.\n");
            return;
        }
    }
    if (playlist->num_songs >= MAX_SONGS) {
        printf("Playlist is full.\n");
        return;
    }
    strcpy(playlist->songs[playlist->num_songs].title, title);
    strcpy(playlist->songs[playlist->num_songs].artist, artist);
    playlist->songs[playlist->num_songs].duration = duration;
    playlist->num_songs++;
}

void play_song(struct Playlist* playlist, int song_index) {
    if (song_index >= playlist->num_songs) {
        printf("Song not found in playlist.\n");
        return;
    }
    printf("Playing %s by %s (%d seconds)\n", playlist->songs[song_index].title, playlist->songs[song_index].artist, playlist->songs[song_index].duration);
}

void delete_song(struct Playlist* playlist, int song_index) {
    if (song_index >= playlist->num_songs) {
        printf("Song not found in playlist.\n");
        return;
    }
    playlist->num_songs--;
    memmove(&playlist->songs[song_index], &playlist->songs[song_index + 1], sizeof(struct Song) * (MAX_SONGS - song_index - 1));
}

int main() {
    struct Playlist playlist;
    playlist.num_songs = 0;

    add_song(&playlist, "Bohemian Rhapsody", "Queen", 183);
    add_song(&playlist, "Stairway to Heaven", "Led Zeppelin", 440);
    add_song(&playlist, "Hotel California", "Eagles", 267);

    play_song(&playlist, 0);
    play_song(&playlist, 1);
    play_song(&playlist, 2);

    delete_song(&playlist, 0);

    play_song(&playlist, 0);
    play_song(&playlist, 1);
    play_song(&playlist, 2);

    return 0;
}
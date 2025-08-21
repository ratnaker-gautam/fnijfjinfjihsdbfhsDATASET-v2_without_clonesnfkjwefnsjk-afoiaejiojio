//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000
#define MAX_NAME_LENGTH 50
#define MAX_ARTIST_LENGTH 50
#define MAX_ALBUM_LENGTH 100
#define MAX_GENRE_LENGTH 20

typedef struct Song {
    char name[MAX_NAME_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int duration;
} Song;

typedef struct Playlist {
    Song songs[MAX_SONGS];
    int num_songs;
} Playlist;

void print_song(const Song *song) {
    printf("%s - %s (%d)\n", song->name, song->artist, song->duration);
}

void print_playlist(const Playlist *playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist->num_songs; i++) {
        print_song(&playlist->songs[i]);
    }
}

void add_song_to_playlist(Playlist *playlist, const Song *song) {
    if (playlist->num_songs >= MAX_SONGS) {
        printf("Playlist is full!\n");
        return;
    }
    playlist->songs[playlist->num_songs] = *song;
    playlist->num_songs++;
}

int main() {
    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", "Rock", 6};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", "Rock", 8};
    Song song3 = {"Thriller", "Michael Jackson", "Thriller", "Pop", 5};
    Song song4 = {"Billie Jean", "Michael Jackson", "Thriller", "Pop", 4};
    Song song5 = {"Smells Like Teen Spirit", "Nirvana", "Nevermind", "Rock", 5};

    Playlist playlist = {{0}};
    add_song_to_playlist(&playlist, &song1);
    add_song_to_playlist(&playlist, &song2);
    add_song_to_playlist(&playlist, &song3);
    add_song_to_playlist(&playlist, &song4);
    add_song_to_playlist(&playlist, &song5);

    print_playlist(&playlist);

    return 0;
}
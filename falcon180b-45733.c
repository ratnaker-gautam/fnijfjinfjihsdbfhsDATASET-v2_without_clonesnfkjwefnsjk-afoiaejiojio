//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 100
#define MAX_ALBUMS 100
#define MAX_PLAYLISTS 100
#define MAX_SONG_LENGTH 100

typedef struct {
    char title[MAX_SONG_LENGTH];
    char artist[MAX_SONG_LENGTH];
    char album[MAX_SONG_LENGTH];
    int length;
} Song;

typedef struct {
    char name[MAX_SONG_LENGTH];
    int num_songs;
    Song songs[MAX_SONGS];
} Playlist;

typedef struct {
    char name[MAX_SONG_LENGTH];
    int num_albums;
    Song albums[MAX_ALBUMS];
} Album;

typedef struct {
    char name[MAX_SONG_LENGTH];
    int num_songs;
    Song songs[MAX_SONGS];
} Artist;

int main() {
    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 6};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 8};
    Song song3 = {"Imagine", "John Lennon", "Imagine", 3};

    Artist artist1 = {"Queen", 3, {song1, song2, song3}};
    Album album1 = {"A Night at the Opera", 1, {song1}};

    Playlist playlist1 = {"My Favorites", 3, {song1, song2, song3}};

    printf("Artist: %s\n", artist1.name);
    printf("Album: %s\n", album1.name);
    printf("Playlist: %s\n", playlist1.name);

    return 0;
}
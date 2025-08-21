//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ALBUMS 50
#define MAX_ARTISTS 50
#define MAX_PLAYLISTS 50
#define MAX_TRACKS_PER_PLAYLIST 100

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int duration;
} Song;

typedef struct {
    char name[100];
    int num_songs;
    Song songs[MAX_SONGS];
} Album;

typedef struct {
    char name[100];
    int num_albums;
    Album albums[MAX_ALBUMS];
} Artist;

typedef struct {
    char name[100];
    int num_artists;
    Artist artists[MAX_ARTISTS];
} Playlist;

int main() {
    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 245};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 460};
    Song song3 = {"Imagine", "John Lennon", "Imagine", 120};
    Song song4 = {"Thriller", "Michael Jackson", "Thriller", 320};
    Song song5 = {"Billie Jean", "Michael Jackson", "Thriller", 240};

    Album album1 = {"Thriller", 2, {song4, song5}};
    Album album2 = {"A Night at the Opera", 2, {song1, song2}};

    Artist artist1 = {"Queen", 2, {album1, album2}};
    Artist artist2 = {"Led Zeppelin", 1, {album2}};
    Artist artist3 = {"Michael Jackson", 2, {album1, album2}};

    Playlist playlist1 = {"My Playlist", 3, {artist1, artist2, artist3}};

    printf("Playlist: %s\n", playlist1.name);
    for (int i = 0; i < playlist1.num_artists; i++) {
        printf("Artist: %s\n", playlist1.artists[i].name);
        for (int j = 0; j < playlist1.artists[i].num_albums; j++) {
            printf("Album: %s\n", playlist1.artists[i].albums[j].name);
            for (int k = 0; k < playlist1.artists[i].albums[j].num_songs; k++) {
                printf("Song: %s - %s\n", playlist1.artists[i].albums[j].songs[k].title, playlist1.artists[i].albums[j].songs[k].artist);
            }
        }
    }

    return 0;
}
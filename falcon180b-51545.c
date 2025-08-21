//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ALBUMS 50
#define MAX_ARTISTS 50
#define MAX_PLAYLISTS 20
#define MAX_GENRES 20

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    char genre[50];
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

typedef struct {
    char name[50];
    int num_genres;
    char genres[MAX_GENRES][50];
} Genre;

Genre genres[MAX_GENRES];
int num_genres = 0;

void add_genre(char *name) {
    strcpy(genres[num_genres].name, name);
    num_genres++;
}

void print_genres() {
    printf("Genres:\n");
    for (int i = 0; i < num_genres; i++) {
        printf("%s\n", genres[i].name);
    }
}

int main() {
    add_genre("Rock");
    add_genre("Pop");
    add_genre("Hip-Hop");
    add_genre("Country");
    print_genres();

    return 0;
}
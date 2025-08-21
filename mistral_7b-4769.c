//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARTISTS 100
#define MAX_SONGS 50
#define MAX_LENGTH 100

typedef struct Song {
    char title[MAX_LENGTH];
    char artist[MAX_LENGTH];
    int length;
} Song;

typedef struct Artist {
    char name[MAX_LENGTH];
    int num_songs;
    Song songs[MAX_SONGS];
} Artist;

Artist artists[MAX_ARTISTS];
int num_artists = 0;

void add_song(Artist* artist, const char* title, int length) {
    if (artist->num_songs == MAX_SONGS) {
        printf("Error: Artist '%s' has reached the maximum number of songs.\n", artist->name);
        return;
    }

    strcpy(artist->songs[artist->num_songs].title, title);
    artist->songs[artist->num_songs].length = length;
    artist->num_songs++;
}

void add_artist(const char* name) {
    if (num_artists == MAX_ARTISTS) {
        printf("Error: Maximum number of artists reached.\n");
        return;
    }

    strcpy(artists[num_artists].name, name);
    num_artists++;
}

void print_artist(const Artist* artist) {
    printf("Artist: %s\n", artist->name);
    printf("Number of songs: %d\n", artist->num_songs);

    for (int i = 0; i < artist->num_songs; i++) {
        printf("Song: %s, Length: %d\n", artist->songs[i].title, artist->songs[i].length);
    }
}

int main() {
    add_artist("Michael Jackson");
    add_song(&artists[0], "Billie Jean", 450);
    add_song(&artists[0], "Thriller", 405);

    add_artist("Madonna");
    add_song(&artists[num_artists], "Like a Virgin", 350);
    add_song(&artists[num_artists], "Material Girl", 330);

    num_artists++;

    print_artist(&artists[0]);
    printf("\n");
    print_artist(&artists[num_artists - 1]);

    return 0;
}
//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARTISTS 100
#define MAX_SONGS 100
#define MAX_CHAR 50

typedef struct {
    char name[MAX_CHAR];
    int num_songs;
    struct artist* next;
} artist;

typedef struct {
    char title[MAX_CHAR];
    int duration;
    char artist[MAX_CHAR];
    int next_song;
    struct song* next;
} song;

artist artists[MAX_ARTISTS];
int num_artists = 0;

song songs[MAX_SONGS];
int num_songs = 0;

void add_artist(char* name) {
    if (num_artists >= MAX_ARTISTS) {
        printf("Error: Maximum number of artists reached.\n");
        return;
    }

    strcpy(artists[num_artists].name, name);
    artists[num_artists].num_songs = 0;
    artists[num_artists].next = NULL;

    num_artists++;
}

int find_artist_index(char* name) {
    for (int i = 0; i < num_artists; i++) {
        if (strcmp(artists[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void add_song(int artist_index, char* title, int duration) {
    if (num_songs >= MAX_SONGS) {
        printf("Error: Maximum number of songs reached.\n");
        return;
    }

    strcpy(songs[num_songs].title, title);
    songs[num_songs].duration = duration;
    strcpy(songs[num_songs].artist, artists[artist_index].name);
    songs[num_songs].next_song = -1;

    artists[artist_index].num_songs++;

    num_songs++;
}

void print_library() {
    for (int i = 0; i < num_artists; i++) {
        printf("\nArtist: %s", artists[i].name);
        printf("\nSongs:\n");

        for (int j = 0; j < artists[i].num_songs; j++) {
            printf("\t%s (Duration: %d)\n", songs[j + i*num_songs].title, songs[j + i*num_songs].duration);
        }
    }
}

int main() {
    add_artist("Queen");
    add_artist("AC/DC");
    add_artist("The Rolling Stones");

    add_song(find_artist_index("Queen"), "Bohemian Rhapsody", 536);
    add_song(find_artist_index("Queen"), "Don't Stop Me Now", 253);

    add_song(find_artist_index("AC/DC"), "Back in Black", 297);
    add_song(find_artist_index("AC/DC"), "Thunderstruck", 233);

    add_song(find_artist_index("The Rolling Stones"), "Paint it Black", 214);
    add_song(find_artist_index("The Rolling Stones"), "Angie", 321);

    print_library();

    return 0;
}
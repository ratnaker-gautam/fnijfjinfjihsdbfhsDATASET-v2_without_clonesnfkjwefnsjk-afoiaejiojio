//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ARTISTS 100
#define MAX_TITLES 50
#define MAX_TRACKS 10
#define MAX_LENGTH 100

typedef struct {
    char artist[MAX_ARTISTS][MAX_LENGTH];
    char title[MAX_TITLES][MAX_LENGTH];
    char tracks[MAX_TITLES][MAX_TRACKS][MAX_LENGTH];
    int num_tracks;
} Album;

Album library[100];
int num_albums = 0;

// Excitedly add a new album to the library
void add_album(const char *artist, const char *title) {
    if (num_albums >= 100) {
        printf("Whoa! Our library is maxed out! Delete some albums first.\n");
        return;
    }

    strcpy(library[num_albums].artist, artist);
    strcpy(library[num_albums].title, title);
    library[num_albums].num_tracks = 0;
}

// Excitedly add a new track to an existing album
void add_track(int index, const char *track) {
    if (index >= 0 && index < num_albums) {
        if (library[index].num_tracks >= MAX_TRACKS) {
            printf("Wow! This album is maxed out! Add more albums first.\n");
            return;
        }

        strcpy(library[index].tracks[library[index].num_tracks], track);
        library[index].num_tracks++;
    } else {
        printf("Uh-oh! That album doesn't exist! Add it first.\n");
    }
}

// Excitedly search for an album by artist name
int find_album_by_artist(const char *artist) {
    for (int i = 0; i < num_albums; i++) {
        if (strcasecmp(library[i].artist, artist) == 0) {
            return i;
        }
    }

    return -1;
}

// Excitedly print all albums and their tracks
void print_library() {
    printf("************************************************************\n");
    printf("*                   Our Exciting Music Library!             *\n");
    printf("************************************************************\n");

    for (int i = 0; i < num_albums; i++) {
        printf("\n%s - %s\n", library[i].artist, library[i].title);
        printf("-------------------------------------------------------\n");

        for (int j = 0; j < library[i].num_tracks; j++) {
            printf("%d. %s\n", j + 1, library[i].tracks[j]);
        }
    }

    printf("************************************************************\n");
}

int main() {
    add_album("The Beatles", "Abbey Road");
    add_album("Pink Floyd", "Dark Side of the Moon");

    add_track(0, "Come Together");
    add_track(0, "Something");
    add_track(0, "Here Comes the Sun");

    add_track(1, "Money");
    add_track(1, "Us and Them");
    add_track(1, "Shine On You Crazy Diamond");

    print_library();

    int index = find_album_by_artist("The Beatles");
    add_track(index, "Let It Be");

    print_library();

    return 0;
}
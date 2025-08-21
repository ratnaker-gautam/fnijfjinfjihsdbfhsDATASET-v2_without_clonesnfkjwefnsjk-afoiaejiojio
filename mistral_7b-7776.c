//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TRACKS 100
#define MAX_TITLE_LEN 50
#define MAX_ARTIST_LEN 30
#define MAX_ALBUM_LEN 20

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Track;

typedef struct {
    Track tracks[MAX_TRACKS];
    int num_tracks;
} Library;

Library library;

void initializeLibrary() {
    library.num_tracks = 0;
}

bool addTrack(const char* title, const char* artist, const char* album) {
    if (library.num_tracks >= MAX_TRACKS) {
        printf("Error: Library is full.\n");
        return false;
    }

    strcpy(library.tracks[library.num_tracks].title, title);
    strcpy(library.tracks[library.num_tracks].artist, artist);
    strcpy(library.tracks[library.num_tracks].album, album);

    library.num_tracks++;

    printf("Successfully added track: %s by %s from album %s.\n", title, artist, album);
    return true;
}

void printLibrary() {
    printf("===== Melodic Muse =====\n");

    for (int i = 0; i < library.num_tracks; i++) {
        printf("|%2d| %-25s by %-15s from %-10s|\n", i + 1, library.tracks[i].title, library.tracks[i].artist, library.tracks[i].album);
    }
}

int main() {
    initializeLibrary();

    addTrack("Blue Danube", "Johann Strauss", "The Blue Danube");
    addTrack("Moonlight Sonata", "Beethoven", "Symphony No. 14");
    addTrack("Hall of the Mountain King", "Edvard Grieg", "Peer Gynt");

    printLibrary();

    return 0;
}
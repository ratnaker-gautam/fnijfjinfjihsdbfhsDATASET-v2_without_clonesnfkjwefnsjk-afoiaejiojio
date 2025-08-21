//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Album {
    char artist[50];
    char title[50];
    int year;
};

struct Song {
    char artist[50];
    char title[50];
    int year;
    struct Album* album;
};

void addAlbum(struct Album* album) {
    if (album->artist[0] == '\0') {
        printf("Error: Artist name cannot be empty.\n");
        return;
    }
    if (album->title[0] == '\0') {
        printf("Error: Album title cannot be empty.\n");
        return;
    }
    if (album->year <= 0) {
        printf("Error: Year cannot be negative.\n");
        return;
    }
    printf("Album added successfully.\n");
}

void addSong(struct Song* song, struct Album* album) {
    if (song->artist[0] == '\0') {
        printf("Error: Artist name cannot be empty.\n");
        return;
    }
    if (song->title[0] == '\0') {
        printf("Error: Song title cannot be empty.\n");
        return;
    }
    if (album->artist[0] == '\0' || album->title[0] == '\0' || album->year <= 0) {
        printf("Error: Album cannot be empty or negative year.\n");
        return;
    }
    printf("Song added successfully.\n");
}

int main() {
    struct Album album1;
    album1.artist[0] = '\0';
    album1.title[0] = '\0';
    album1.year = 0;
    addAlbum(&album1);
    struct Song song1;
    song1.artist[0] = '\0';
    song1.title[0] = '\0';
    song1.year = 0;
    song1.album = &album1;
    addSong(&song1, &album1);
    return 0;
}
//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC_TITLES 100
#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 100
#define MAX_ALBUM_LENGTH 100

struct music_title {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
};

int main() {
    int num_music_titles = 0;
    struct music_title library[MAX_MUSIC_TITLES];

    // Initialize library with default values
    for (int i = 0; i < MAX_MUSIC_TITLES; i++) {
        strcpy(library[i].title, "Unknown Title");
        strcpy(library[i].artist, "Unknown Artist");
        strcpy(library[i].album, "Unknown Album");
    }

    // Add music titles to library
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
    while (num_music_titles < MAX_MUSIC_TITLES) {
        printf("Enter music title, artist, and album (or enter 'done' to finish):\n");
        scanf("%s %s %s", title, artist, album);
        if (strcmp(title, "done") == 0) {
            break;
        }
        strcpy(library[num_music_titles].title, title);
        strcpy(library[num_music_titles].artist, artist);
        strcpy(library[num_music_titles].album, album);
        num_music_titles++;
    }

    // Display library
    printf("Music library:\n");
    for (int i = 0; i < num_music_titles; i++) {
        printf("%d. %s by %s, from album %s\n", i+1, library[i].title, library[i].artist, library[i].album);
    }

    return 0;
}
//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
} Song;

void print_song(Song *song) {
    printf("Title: %s\n", song->title);
    printf("Artist: %s\n", song->artist);
    printf("Album: %s\n", song->album);
    printf("Year: %d\n", song->year);
    printf("\n");
}

int main() {
    // Create an array of songs
    Song songs[] = {
        {
            .title = "Bohemian Rhapsody",
            .artist = "Queen",
            .album = "A Night at the Opera",
            .year = 1975
        },
        {
            .title = "Hotel California",
            .artist = "Eagles",
            .album = "Hotel California",
            .year = 1976
        },
        {
            .title = "Stairway to Heaven",
            .artist = "Led Zeppelin",
            .album = "Led Zeppelin IV",
            .year = 1971
        }
    };

    // Get the number of songs in the array
    int num_songs = sizeof(songs) / sizeof(Song);

    // Print the list of songs
    for (int i = 0; i < num_songs; i++) {
        print_song(&songs[i]);
    }

    return 0;
}
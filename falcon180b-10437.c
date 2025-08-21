//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of songs that can be stored in the library
#define MAX_SONGS 100

// Define the structure for a song in the library
typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int year;
    int duration;
} Song;

// Function to compare two songs based on their titles
int compare_songs(const void *a, const void *b) {
    Song *song1 = (Song *)a;
    Song *song2 = (Song *)b;
    return strcmp(song1->title, song2->title);
}

// Function to display the library in alphabetical order by song title
void display_library() {
    Song library[MAX_SONGS];
    int num_songs = 0;

    // Read in the library from a file
    FILE *fp = fopen("library.txt", "rb");
    if (fp == NULL) {
        printf("Error: library file not found.\n");
        exit(1);
    }
    while (fread(&library[num_songs], sizeof(Song), 1, fp) == 1) {
        num_songs++;
    }
    fclose(fp);

    // Sort the library by song title
    qsort(library, num_songs, sizeof(Song), compare_songs);

    // Display the library
    printf("Song Title\tArtist\tAlbum\tYear\tDuration\n");
    for (int i = 0; i < num_songs; i++) {
        printf("%s\t%s\t%s\t%d\t%d\n", library[i].title, library[i].artist, library[i].album, library[i].year, library[i].duration);
    }
}

int main() {
    display_library();
    return 0;
}
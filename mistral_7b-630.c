//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SONGS 100
#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 50

typedef struct Song {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
} Song;

typedef struct Library {
    Song songs[MAX_SONGS];
    int num_songs;
} Library;

void add_song(Library *library, const char *title, const char *artist) {
    if (library->num_songs >= MAX_SONGS) {
        fprintf(stderr, "Library is full\n");
        return;
    }
    strcpy(library->songs[library->num_songs].title, title);
    strcpy(library->songs[library->num_songs].artist, artist);
    library->num_songs++;
}

void print_library(Library library) {
    printf("---------------------\n");
    printf("| Title             | Artist          |\n");
    printf("---------------------\n");
    for (int i = 0; i < library.num_songs; i++) {
        printf("| %-40s | %-20s |\n", library.songs[i].title, library.songs[i].artist);
    }
    printf("---------------------\n");
}

int main() {
    Library my_music_lib;
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];

    add_song(&my_music_lib, "Bohemian Rhapsody", "Queen");
    add_song(&my_music_lib, "Another Brick in the Wall", "Pink Floyd");
    add_song(&my_music_lib, "Stairway to Heaven", "Led Zeppelin");
    add_song(&my_music_lib, "Back in Black", "AC/DC");
    add_song(&my_music_lib, "Hotel California", "Eagles");

    print_library(my_music_lib);

    return 0;
}
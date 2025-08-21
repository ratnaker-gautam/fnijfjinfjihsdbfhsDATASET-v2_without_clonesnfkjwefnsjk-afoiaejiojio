//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track;
} Song;

typedef struct {
    Song songs[100];
    int num_songs;
} Library;

void add_song(Library *library, Song song) {
    if (library->num_songs < 100) {
        library->songs[library->num_songs] = song;
        library->num_songs++;
    } else {
        printf("Library is full!\n");
    }
}

void print_library(Library *library) {
    for (int i = 0; i < library->num_songs; i++) {
        printf("%s - %s (%s, %d, track %d)\n", library->songs[i].title, library->songs[i].artist, library->songs[i].album, library->songs[i].year, library->songs[i].track);
    }
}

void search_library(Library *library, char *query) {
    for (int i = 0; i < library->num_songs; i++) {
        if (strstr(library->songs[i].title, query) != NULL || strstr(library->songs[i].artist, query) != NULL || strstr(library->songs[i].album, query) != NULL) {
            printf("%s - %s (%s, %d, track %d)\n", library->songs[i].title, library->songs[i].artist, library->songs[i].album, library->songs[i].year, library->songs[i].track);
        }
    }
}

void remove_song(Library *library, char *title) {
    for (int i = 0; i < library->num_songs; i++) {
        if (strcmp(library->songs[i].title, title) == 0) {
            for (int j = i; j < library->num_songs - 1; j++) {
                library->songs[j] = library->songs[j + 1];
            }
            library->num_songs--;
            break;
        }
    }
}

int main() {
    Library library;
    library.num_songs = 0;

    // Add some songs to the library
    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1};
    add_song(&library, song1);
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 1};
    add_song(&library, song2);
    Song song3 = {"Hotel California", "Eagles", "Hotel California", 1976, 1};
    add_song(&library, song3);

    // Print the library
    printf("Library:\n");
    print_library(&library);

    // Search the library for a song
    printf("Searching for \"Bohemian Rhapsody\":\n");
    search_library(&library, "Bohemian Rhapsody");

    // Remove a song from the library
    printf("Removing \"Hotel California\":\n");
    remove_song(&library, "Hotel California");

    // Print the library again
    printf("Library after removing \"Hotel California\":\n");
    print_library(&library);

    return 0;
}
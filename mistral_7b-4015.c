//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_TRACKS 500
#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 50
#define MAX_GENRE_LENGTH 20
#define MAX_YEAR_LENGTH 5

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int year;
} Track;

typedef struct {
    Track tracks[MAX_TRACKS];
    int num_tracks;
} Library;

void initializeLibrary(Library *library) {
    library->num_tracks = 0;
}

bool addTrack(Library *library, const char *title, const char *artist, const char *genre, int year) {
    if (library->num_tracks < MAX_TRACKS) {
        strcpy(library->tracks[library->num_tracks].title, title);
        strcpy(library->tracks[library->num_tracks].artist, artist);
        strcpy(library->tracks[library->num_tracks].genre, genre);
        library->tracks[library->num_tracks].year = year;
        library->num_tracks++;
        return true;
    }
    return false;
}

void printLibrary(const Library *library) {
    printf("***** Music Library *****\n");
    for (int i = 0; i < library->num_tracks; i++) {
        printf("%d. %s by %s (%s) - %d\n", i + 1, library->tracks[i].title, library->tracks[i].artist, library->tracks[i].genre, library->tracks[i].year);
    }
}

void searchLibrary(const Library *library, const char *query) {
    printf("Search results for '%s':\n", query);
    for (int i = 0; i < library->num_tracks; i++) {
        bool match = false;
        if (strstr(library->tracks[i].title, query) || strstr(library->tracks[i].artist, query) || strstr(library->tracks[i].genre, query)) {
            printf("%d. %s by %s (%s) - %d\n", i + 1, library->tracks[i].title, library->tracks[i].artist, library->tracks[i].genre, library->tracks[i].year);
            match = true;
        }
        if (!match && strcmp(query, "")) continue;
    }
    if (strcmp(query, "")) printf("No results found.\n");
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);

    addTrack(&myLibrary, "Stairway to Heaven", "Led Zeppelin", "Rock", 1971);
    addTrack(&myLibrary, "Bohemian Rhapsody", "Queen", "Rock", 1975);
    addTrack(&myLibrary, "Imagine", "John Lennon", "Rock", 1971);
    addTrack(&myLibrary, "Sweet Child O' Mine", "Guns N' Roses", "Rock", 1988);

    printLibrary(&myLibrary);
    searchLibrary(&myLibrary, "Rock");
    searchLibrary(&myLibrary, "John Lennon");

    return 0;
}
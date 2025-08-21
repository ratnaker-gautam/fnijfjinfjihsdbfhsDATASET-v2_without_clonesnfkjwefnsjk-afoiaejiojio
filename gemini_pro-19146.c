//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

typedef struct song {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track_number;
} song;

song library[MAX_SONGS];
int num_songs = 0;

void add_song(char *title, char *artist, char *album, int year, int track_number) {
    if (num_songs >= MAX_SONGS) {
        printf("Error: Library is full.\n");
        return;
    }

    strcpy(library[num_songs].title, title);
    strcpy(library[num_songs].artist, artist);
    strcpy(library[num_songs].album, album);
    library[num_songs].year = year;
    library[num_songs].track_number = track_number;

    num_songs++;
}

void print_library() {
    for (int i = 0; i < num_songs; i++) {
        printf("%s - %s (%s, %d, %d)\n",
            library[i].title,
            library[i].artist,
            library[i].album,
            library[i].year,
            library[i].track_number);
    }
}

void search_library(char *query) {
    for (int i = 0; i < num_songs; i++) {
        if (strstr(library[i].title, query) ||
            strstr(library[i].artist, query) ||
            strstr(library[i].album, query)) {
            printf("%s - %s (%s, %d, %d)\n",
                library[i].title,
                library[i].artist,
                library[i].album,
                library[i].year,
                library[i].track_number);
        }
    }
}

void delete_song(char *title) {
    for (int i = 0; i < num_songs; i++) {
        if (strcmp(library[i].title, title) == 0) {
            for (int j = i + 1; j < num_songs; j++) {
                library[j - 1] = library[j];
            }

            num_songs--;
            break;
        }
    }
}

int main() {
    add_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1);
    add_song("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 1);
    add_song("Hotel California", "Eagles", "Hotel California", 1976, 1);
    add_song("Imagine", "John Lennon", "Imagine", 1971, 1);
    add_song("Hey Jude", "The Beatles", "Hey Jude", 1968, 1);

    print_library();

    printf("\nSearching for \"Queen\":\n");
    search_library("Queen");

    printf("\nDeleting \"Bohemian Rhapsody\":\n");
    delete_song("Bohemian Rhapsody");

    print_library();

    return 0;
}
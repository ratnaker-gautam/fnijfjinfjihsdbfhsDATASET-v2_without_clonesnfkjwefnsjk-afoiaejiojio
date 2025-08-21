//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SONGS 100

typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int duration;
} Song;

Song library[MAX_SONGS];
int num_songs = 0;

void add_song(const char *title, const char *artist, const char *album, int year, int duration) {
    if (num_songs >= MAX_SONGS) {
        printf("Library is full.\n");
        return;
    }

    strcpy(library[num_songs].title, title);
    strcpy(library[num_songs].artist, artist);
    strcpy(library[num_songs].album, album);
    library[num_songs].year = year;
    library[num_songs].duration = duration;

    num_songs++;
}

void print_library() {
    printf("----Music Library-----\n");
    for (int i = 0; i < num_songs; i++) {
        printf("%d. %s - %s (%d)\n", i+1, library[i].title, library[i].artist, library[i].year);
    }
}

bool search_song(const char *title) {
    for (int i = 0; i < num_songs; i++) {
        if (strcmp(library[i].title, title) == 0) {
            printf("Found song: %s - %s (%d)\n", library[i].title, library[i].artist, library[i].year);
            return true;
        }
    }

    printf("Song not found.\n");
    return false;
}

int main() {
    add_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 551);
    add_song("Another One Bites the Dust", "Queen", "Queen II", 1974, 266);
    add_song("We Will Rock You", "Queen", "Queen II", 1974, 201);

    print_library();

    search_song("Another One Bites the Dust");

    return 0;
}
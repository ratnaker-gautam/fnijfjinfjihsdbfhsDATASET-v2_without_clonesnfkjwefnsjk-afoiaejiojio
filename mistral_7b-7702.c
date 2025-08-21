//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000
#define MAX_CHAR 50

typedef struct Song {
    char title[MAX_CHAR];
    char artist[MAX_CHAR];
    int release_year;
} Song;

Song library[MAX_SONGS];
int num_songs = 0;

void add_song(const char* title, const char* artist, int year) {
    if (num_songs < MAX_SONGS) {
        strcpy(library[num_songs].title, title);
        strcpy(library[num_songs].artist, artist);
        library[num_songs].release_year = year;
        num_songs++;
    } else {
        printf("Library is full.\n");
    }
}

void remove_song(int index) {
    if (index >= 0 && index < num_songs) {
        memmove(&library[index], &library[index + 1], (num_songs - index - 1) * sizeof(Song));
        num_songs--;
    } else {
        printf("Invalid index.\n");
    }
}

void search_songs(const char* keyword) {
    for (int i = 0; i < num_songs; i++) {
        int title_match = strstr(library[i].title, keyword) != NULL;
        int artist_match = strstr(library[i].artist, keyword) != NULL;

        if (title_match || artist_match) {
            printf("Title: %s\n", library[i].title);
            printf("Artist: %s\n", library[i].artist);
            printf("Release Year: %d\n", library[i].release_year);
            printf("\n");
        }
    }
}

int main() {
    add_song("Bohemian Rhapsody", "Queen", 1975);
    add_song("We Will Rock You", "Queen", 1977);
    add_song("Another One Bites the Dust", "Queen", 1980);

    search_songs("queen");

    remove_song(1);

    search_songs("queen");

    return 0;
}
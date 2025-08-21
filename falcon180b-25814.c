//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SONGS 100
#define MAX_TITLE_LEN 100
#define MAX_ARTIST_LEN 100

struct Song {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    int duration;
};

void addSong(struct Song* library, int numSongs, char* title, char* artist, int duration) {
    if (numSongs >= MAX_SONGS) {
        printf("Error: Library is full.\n");
        return;
    }
    strcpy(library[numSongs].title, title);
    strcpy(library[numSongs].artist, artist);
    library[numSongs].duration = duration;
    numSongs++;
}

void printLibrary(struct Song* library, int numSongs) {
    printf("Library:\n");
    for (int i = 0; i < numSongs; i++) {
        printf("%d. %s - %s (%d seconds)\n", i+1, library[i].title, library[i].artist, library[i].duration);
    }
}

void searchLibrary(struct Song* library, int numSongs, char* query) {
    char* token = strtok(query, " ");
    while (token!= NULL) {
        int result = 0;
        for (int i = 0; i < numSongs; i++) {
            if (strstr(library[i].title, token)!= NULL || strstr(library[i].artist, token)!= NULL) {
                printf("%s\n", library[i].title);
                result = 1;
                break;
            }
        }
        if (result == 0) {
            printf("No results found.\n");
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    struct Song library[MAX_SONGS];
    int numSongs = 0;

    addSong(library, numSongs, "Bohemian Rhapsody", "Queen", 183);
    addSong(library, numSongs, "Stairway to Heaven", "Led Zeppelin", 504);
    addSong(library, numSongs, "Imagine", "John Lennon", 131);

    printf("Initial library:\n");
    printLibrary(library, numSongs);

    char* query = "Queen Stairway";
    searchLibrary(library, numSongs, query);

    query = "John Lennon Imagine";
    searchLibrary(library, numSongs, query);

    return 0;
}
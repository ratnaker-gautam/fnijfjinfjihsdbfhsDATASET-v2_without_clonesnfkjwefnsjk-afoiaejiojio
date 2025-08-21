//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000

struct Song {
    char title[50];
    char artist[50];
    int duration;
};

struct Library {
    int numSongs;
    struct Song songs[MAX_SONGS];
};

void addSong(struct Library* library, char* title, char* artist, int duration) {
    if (library->numSongs >= MAX_SONGS) {
        printf("Library is full!\n");
        return;
    }
    strcpy(library->songs[library->numSongs].title, title);
    strcpy(library->songs[library->numSongs].artist, artist);
    library->songs[library->numSongs].duration = duration;
    library->numSongs++;
}

void displaySongs(struct Library* library) {
    printf("Library contents:\n");
    for (int i = 0; i < library->numSongs; i++) {
        printf("%d. %s - %s (%d seconds)\n", i + 1, library->songs[i].title, library->songs[i].artist, library->songs[i].duration);
    }
}

void searchSong(struct Library* library, char* searchTerm) {
    printf("Searching for '%s'...\n", searchTerm);
    for (int i = 0; i < library->numSongs; i++) {
        if (strstr(library->songs[i].title, searchTerm)!= NULL || strstr(library->songs[i].artist, searchTerm)!= NULL) {
            printf("%s - %s\n", library->songs[i].title, library->songs[i].artist);
        }
    }
}

int main() {
    struct Library library = {0};

    addSong(&library, "Bohemian Rhapsody", "Queen", 245);
    addSong(&library, "Stairway to Heaven", "Led Zeppelin", 600);
    addSong(&library, "Imagine", "John Lennon", 180);

    displaySongs(&library);

    searchSong(&library, "Queen");

    return 0;
}
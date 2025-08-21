//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLES 50
#define MAX_ARTISTS 50
#define MAX_GENRES 10
#define MAX_LENGTH 100

typedef struct Song {
    char title[MAX_LENGTH];
    char artist[MAX_LENGTH];
    char genre[MAX_GENRES][MAX_LENGTH];
    int length;
} Song;

typedef struct Library {
    Song songs[MAX_TITLES];
    int count;
} Library;

void addSong(Library *lib, char *title, char *artist, char *genre, int length) {
    if (lib->count < MAX_TITLES) {
        strcpy(lib->songs[lib->count].title, title);
        strcpy(lib->songs[lib->count].artist, artist);
        strcpy(lib->songs[lib->count].genre[0], genre);
        lib->songs[lib->count].length = length;
        lib->count++;
    } else {
        printf("Library is full.\n");
    }
}

void printSongs(Library lib) {
    for (int i = 0; i < lib.count; i++) {
        printf("%s by %s (%s) - %d seconds\n", lib.songs[i].title, lib.songs[i].artist, lib.songs[i].genre[0], lib.songs[i].length);
    }
}

int main() {
    Library lib = {0};

    addSong(&lib, "Bohemian Rhapsody", "Queen", "Rock", 551);
    addSong(&lib, "Stairway to Heaven", "Led Zeppelin", "Classic Rock", 801);
    addSong(&lib, "Back in Black", "AC/DC", "Hard Rock", 244);

    printSongs(lib);

    return 0;
}
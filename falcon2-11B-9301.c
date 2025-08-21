//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char title[MAX_LEN];
    char artist[MAX_LEN];
    int genre;
    int duration;
} Song;

typedef struct {
    Song song[100];
    int size;
} MusicLibrary;

void printLibrary(MusicLibrary* lib) {
    printf("Music Library:\n");
    for (int i = 0; i < lib->size; i++) {
        printf("Title: %s, Artist: %s, Genre: %d, Duration: %d\n", lib->song[i].title, lib->song[i].artist, lib->song[i].genre, lib->song[i].duration);
    }
}

void addSong(MusicLibrary* lib, char* title, char* artist, int genre, int duration) {
    if (lib->size >= MAX_LEN) {
        printf("Library is full.\n");
        return;
    }
    strcpy(lib->song[lib->size].title, title);
    strcpy(lib->song[lib->size].artist, artist);
    lib->song[lib->size].genre = genre;
    lib->song[lib->size].duration = duration;
    lib->size++;
}

void removeSong(MusicLibrary* lib, char* title, char* artist) {
    for (int i = 0; i < lib->size; i++) {
        if (strcmp(lib->song[i].title, title) == 0 && strcmp(lib->song[i].artist, artist) == 0) {
            memmove(&lib->song[i], &lib->song[i + 1], (lib->size - (i + 1)) * sizeof(Song));
            lib->size--;
            break;
        }
    }
}

int main() {
    MusicLibrary lib;
    lib.size = 0;

    addSong(&lib, "Dream Weaver", "Gary Wright", 1, 4);
    addSong(&lib, "The Wind Cries Mary", "Jimi Hendrix", 3, 4);
    addSong(&lib, "Stairway to Heaven", "Led Zeppelin", 4, 8);
    addSong(&lib, "Hotel California", "Eagles", 4, 7);

    printLibrary(&lib);

    removeSong(&lib, "Dream Weaver", "Gary Wright");

    printLibrary(&lib);

    return 0;
}
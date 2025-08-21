//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 1000
#define MAX_LENGTH 100

typedef struct {
    char title[MAX_LENGTH];
    char artist[MAX_LENGTH];
    int length;
} track;

typedef struct {
    int numTracks;
    track tracks[MAX_TRACKS];
} library;

library createLibrary() {
    library newLib;
    newLib.numTracks = 0;
    return newLib;
}

void addTrack(library lib, const char* title, const char* artist, int length) {
    if (lib.numTracks >= MAX_TRACKS) {
        printf("Library is full, cannot add more tracks.\n");
        return;
    }

    track newTrack;
    strncpy(newTrack.title, title, MAX_LENGTH);
    strncpy(newTrack.artist, artist, MAX_LENGTH);
    newTrack.length = length;

    lib.tracks[lib.numTracks] = newTrack;
    lib.numTracks++;
}

void printLibrary(library lib) {
    printf("Library:\n");
    for (int i = 0; i < lib.numTracks; i++) {
        printf("Track %d: %s - %s (%d seconds)\n", i + 1, lib.tracks[i].title, lib.tracks[i].artist, lib.tracks[i].length);
    }
}

int main() {
    library myLib = createLibrary();

    addTrack(myLib, "Track 1", "Artist 1", 100);
    addTrack(myLib, "Track 2", "Artist 2", 120);
    addTrack(myLib, "Track 3", "Artist 3", 80);

    printLibrary(myLib);

    return 0;
}
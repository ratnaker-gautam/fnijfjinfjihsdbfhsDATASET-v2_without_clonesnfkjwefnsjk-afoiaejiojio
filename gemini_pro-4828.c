//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct track {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int length;
};

struct library {
    struct track tracks[100];
    int num_tracks;
};

void add_track(struct library *library, struct track track) {
    library->tracks[library->num_tracks] = track;
    library->num_tracks++;
}

void print_library(struct library *library) {
    for (int i = 0; i < library->num_tracks; i++) {
        printf("%s - %s - %s - %d - %d\n", library->tracks[i].title, library->tracks[i].artist, library->tracks[i].album, library->tracks[i].year, library->tracks[i].length);
    }
}

int main() {
    struct library library;
    library.num_tracks = 0;

    struct track track1;
    strcpy(track1.title, "Bohemian Rhapsody");
    strcpy(track1.artist, "Queen");
    strcpy(track1.album, "A Night at the Opera");
    track1.year = 1975;
    track1.length = 585;

    add_track(&library, track1);

    struct track track2;
    strcpy(track2.title, "Stairway to Heaven");
    strcpy(track2.artist, "Led Zeppelin");
    strcpy(track2.album, "Led Zeppelin IV");
    track2.year = 1971;
    track2.length = 802;

    add_track(&library, track2);

    struct track track3;
    strcpy(track3.title, "Child in Time");
    strcpy(track3.artist, "Deep Purple");
    strcpy(track3.album, "Machine Head");
    track3.year = 1972;
    track3.length = 1016;

    add_track(&library, track3);

    print_library(&library);

    return 0;
}
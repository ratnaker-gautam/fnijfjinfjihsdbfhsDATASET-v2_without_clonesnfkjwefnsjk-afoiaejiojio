//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct music_library {
    char *name;
    char *artist;
    char *album;
    int year;
    int track_number;
    int duration;
} music_library;

void print_music_library(const music_library *library) {
    printf("Name: %s\n", library->name);
    printf("Artist: %s\n", library->artist);
    printf("Album: %s\n", library->album);
    printf("Year: %d\n", library->year);
    printf("Track Number: %d\n", library->track_number);
    printf("Duration: %d\n", library->duration);
}

int main() {
    music_library library[10];

    library[0] = (music_library) {
        .name = "Bohemian Rhapsody",
        .artist = "Queen",
        .album = "A Night at the Opera",
        .year = 1975,
        .track_number = 1,
        .duration = 540
    };

    library[1] = (music_library) {
        .name = "Stairway to Heaven",
        .artist = "Led Zeppelin",
        .album = "Led Zeppelin IV",
        .year = 1971,
        .track_number = 4,
        .duration = 802
    };

    library[2] = (music_library) {
        .name = "Hotel California",
        .artist = "Eagles",
        .album = "Hotel California",
        .year = 1976,
        .track_number = 3,
        .duration = 620
    };

    library[3] = (music_library) {
        .name = "Imagine",
        .artist = "John Lennon",
        .album = "Imagine",
        .year = 1971,
        .track_number = 3,
        .duration = 310
    };

    library[4] = (music_library) {
        .name = "Smells Like Teen Spirit",
        .artist = "Nirvana",
        .album = "Nevermind",
        .year = 1991,
        .track_number = 1,
        .duration = 300
    };

    library[5] = (music_library) {
        .name = "Wonderwall",
        .artist = "Oasis",
        .album = "(What's the Story) Morning Glory?",
        .year = 1995,
        .track_number = 2,
        .duration = 420
    };

    library[6] = (music_library) {
        .name = "Losing My Religion",
        .artist = "R.E.M.",
        .album = "Out of Time",
        .year = 1991,
        .track_number = 1,
        .duration = 400
    };

    library[7] = (music_library) {
        .name = "Billie Jean",
        .artist = "Michael Jackson",
        .album = "Thriller",
        .year = 1982,
        .track_number = 2,
        .duration = 450
    };

    library[8] = (music_library) {
        .name = "Sweet Child O' Mine",
        .artist = "Guns N' Roses",
        .album = "Appetite for Destruction",
        .year = 1987,
        .track_number = 4,
        .duration = 550
    };

    library[9] = (music_library) {
        .name = "Livin' on a Prayer",
        .artist = "Bon Jovi",
        .album = "Slippery When Wet",
        .year = 1986,
        .track_number = 1,
        .duration = 420
    };

    for (int i = 0; i < 10; i++) {
        print_music_library(&library[i]);
        printf("\n");
    }

    return 0;
}
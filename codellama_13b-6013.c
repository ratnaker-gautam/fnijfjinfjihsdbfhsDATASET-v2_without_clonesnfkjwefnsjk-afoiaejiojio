//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: shape shifting
/*
 * Music Library Management System in C
 *
 * This program allows users to manage a music library by adding, removing, and
 * searching for songs. It also allows users to view the current library and
 * its contents.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a song
struct song {
    char title[50];
    char artist[50];
    char album[50];
    int year;
};

// Define the structure for the music library
struct library {
    int count;
    struct song songs[100];
};

// Define the functions for the music library
void add_song(struct library *lib, struct song song);
void remove_song(struct library *lib, int index);
void search_song(struct library *lib, char *title);
void print_library(struct library *lib);

// Implement the functions
void add_song(struct library *lib, struct song song) {
    lib->songs[lib->count] = song;
    lib->count++;
}

void remove_song(struct library *lib, int index) {
    if (index >= 0 && index < lib->count) {
        for (int i = index; i < lib->count - 1; i++) {
            lib->songs[i] = lib->songs[i + 1];
        }
        lib->count--;
    }
}

void search_song(struct library *lib, char *title) {
    for (int i = 0; i < lib->count; i++) {
        if (strcmp(lib->songs[i].title, title) == 0) {
            printf("Song found: %s by %s on %s (%d)\n",
                   lib->songs[i].title, lib->songs[i].artist,
                   lib->songs[i].album, lib->songs[i].year);
        }
    }
}

void print_library(struct library *lib) {
    for (int i = 0; i < lib->count; i++) {
        printf("%d. %s by %s on %s (%d)\n", i + 1,
               lib->songs[i].title, lib->songs[i].artist,
               lib->songs[i].album, lib->songs[i].year);
    }
}

// Main function
int main() {
    // Create a music library
    struct library lib;
    lib.count = 0;

    // Add some songs to the library
    struct song song1 = {"Song 1", "Artist 1", "Album 1", 2022};
    struct song song2 = {"Song 2", "Artist 2", "Album 2", 2023};
    struct song song3 = {"Song 3", "Artist 3", "Album 3", 2024};
    add_song(&lib, song1);
    add_song(&lib, song2);
    add_song(&lib, song3);

    // Remove a song from the library
    remove_song(&lib, 0);

    // Search for a song in the library
    search_song(&lib, "Song 2");

    // Print the library
    print_library(&lib);

    return 0;
}
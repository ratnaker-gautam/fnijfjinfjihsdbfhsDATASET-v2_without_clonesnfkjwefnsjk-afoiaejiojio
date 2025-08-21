//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: romantic
// C Music Library Management System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store song information
struct Song {
    char title[100];
    char artist[100];
    char genre[100];
    int year;
    char rating[10];
};

// Structure to store library information
struct Library {
    struct Song songs[100];
    int num_songs;
};

// Function to add a song to the library
void add_song(struct Library *library, struct Song song) {
    library->songs[library->num_songs] = song;
    library->num_songs++;
}

// Function to remove a song from the library
void remove_song(struct Library *library, int index) {
    for (int i = index; i < library->num_songs - 1; i++) {
        library->songs[i] = library->songs[i + 1];
    }
    library->num_songs--;
}

// Function to display all songs in the library
void display_songs(struct Library *library) {
    for (int i = 0; i < library->num_songs; i++) {
        printf("%d. %s - %s (%s, %d, %s)\n", i + 1, library->songs[i].title, library->songs[i].artist, library->songs[i].genre, library->songs[i].year, library->songs[i].rating);
    }
}

int main() {
    // Initialize library with some default songs
    struct Library library = {
        .num_songs = 5,
        .songs = {
            {"Song 1", "Artist 1", "Genre 1", 2020, "5/10"},
            {"Song 2", "Artist 2", "Genre 2", 2019, "8/10"},
            {"Song 3", "Artist 3", "Genre 3", 2018, "7/10"},
            {"Song 4", "Artist 4", "Genre 4", 2017, "9/10"},
            {"Song 5", "Artist 5", "Genre 5", 2016, "6/10"}
        }
    };

    // Add a new song to the library
    struct Song new_song = {"Song 6", "Artist 6", "Genre 6", 2015, "8/10"};
    add_song(&library, new_song);

    // Remove a song from the library
    remove_song(&library, 2);

    // Display all songs in the library
    display_songs(&library);

    return 0;
}
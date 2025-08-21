//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the size of the array
#define SIZE 10

// Define the data structure for a song
typedef struct song {
    char title[50];
    char artist[50];
    int year;
    int rating;
} song;

// Function to add a new song to the library
void addSong(song* library, char* title, char* artist, int year, int rating) {
    // Create a new song
    song newSong;
    strcpy(newSong.title, title);
    strcpy(newSong.artist, artist);
    newSong.year = year;
    newSong.rating = rating;

    // If the library is full, print an error message and exit
    if (library[0].rating == 10) {
        printf("Library is full. Cannot add new song.\n");
        exit(1);
    }

    // Add the new song to the library
    for (int i = 0; i < SIZE; i++) {
        if (library[i].rating == 0) {
            strcpy(library[i].title, title);
            strcpy(library[i].artist, artist);
            library[i].year = year;
            library[i].rating = rating;
            break;
        }
    }
}

// Function to remove a song from the library
void removeSong(song* library, char* title, char* artist, int year) {
    // Search for the song in the library
    int index = 0;
    for (; index < SIZE; index++) {
        if (strcmp(library[index].title, title) == 0 && strcmp(library[index].artist, artist) == 0 && library[index].year == year) {
            break;
        }
    }

    // If the song is not found, print an error message and exit
    if (index == SIZE) {
        printf("Song not found. Cannot remove song.\n");
        exit(1);
    }

    // Remove the song from the library
    for (int i = index; i < SIZE - 1; i++) {
        library[i] = library[i + 1];
    }
    library[SIZE - 1].rating = 0;
}

// Function to display the library
void displayLibrary(song* library) {
    // Print the library
    printf("Library:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%s - %s (%d)\n", library[i].title, library[i].artist, library[i].year);
    }
}

int main() {
    // Create a library of size 10
    song library[SIZE];
    for (int i = 0; i < SIZE; i++) {
        strcpy(library[i].title, "Empty");
        strcpy(library[i].artist, "Empty");
        library[i].year = 0;
        library[i].rating = 0;
    }

    // Add some songs to the library
    addSong(library, "Bohemian Rhapsody", "Queen", 1975, 10);
    addSong(library, "Imagine", "John Lennon", 1971, 9);
    addSong(library, "Stairway to Heaven", "Led Zeppelin", 1971, 8);
    addSong(library, "Hotel California", "Eagles", 1976, 7);
    addSong(library, "Sweet Child O' Mine", "Guns N' Roses", 1987, 6);
    addSong(library, "Back in Black", "AC/DC", 1980, 5);
    addSong(library, "Thriller", "Michael Jackson", 1982, 4);
    addSong(library, "Purple Rain", "Prince", 1984, 3);
    addSong(library, "Sgt. Pepper's Lonely Hearts Club Band", "Beatles", 1967, 2);
    addSong(library, "Abbey Road", "Beatles", 1969, 1);

    // Display the library
    displayLibrary(library);

    // Remove a song from the library
    removeSong(library, "Imagine", "John Lennon", 1971);

    // Display the library again
    displayLibrary(library);

    return 0;
}
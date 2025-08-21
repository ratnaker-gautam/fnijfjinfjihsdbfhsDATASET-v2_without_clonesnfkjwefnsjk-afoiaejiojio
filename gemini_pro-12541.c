//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store data about a single music file
typedef struct Song {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track_number;
} Song;

// Array of songs to represent the music library
Song library[100];
int num_songs = 0;

// Function to add a new song to the library
void add_song(char *title, char *artist, char *album, int year, int track_number) {
    // Check if the library is full
    if (num_songs == 100) {
        printf("Error: Library is full.\n");
        return;
    }

    // Create a new song and copy the data into it
    Song new_song;
    strcpy(new_song.title, title);
    strcpy(new_song.artist, artist);
    strcpy(new_song.album, album);
    new_song.year = year;
    new_song.track_number = track_number;

    // Add the new song to the library
    library[num_songs] = new_song;
    num_songs++;
}

// Function to print the library
void print_library() {
    for (int i = 0; i < num_songs; i++) {
        printf("%d. %s - %s (%s, %d)\n", i + 1, library[i].title, library[i].artist, library[i].album, library[i].year);
    }
}

// Function to search for a song by title
void search_by_title(char *title) {
    for (int i = 0; i < num_songs; i++) {
        if (strcmp(library[i].title, title) == 0) {
            printf("Found song: %s - %s (%s, %d)\n", library[i].title, library[i].artist, library[i].album, library[i].year);
            return;
        }
    }

    printf("Song not found.\n");
}

// Function to search for a song by artist
void search_by_artist(char *artist) {
    for (int i = 0; i < num_songs; i++) {
        if (strcmp(library[i].artist, artist) == 0) {
            printf("Found song: %s - %s (%s, %d)\n", library[i].title, library[i].artist, library[i].album, library[i].year);
        }
    }

    printf("No songs found by that artist.\n");
}

// Main function
int main() {
    // Add some songs to the library
    add_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1);
    add_song("Strawberry Fields Forever", "The Beatles", "Sgt. Pepper's Lonely Hearts Club Band", 1967, 2);
    add_song("Imagine", "John Lennon", "Imagine", 1971, 1);
    add_song("Hotel California", "The Eagles", "Hotel California", 1976, 1);
    add_song("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 4);

    // Print the library
    printf("Music Library:\n");
    print_library();

    // Search for a song by title
    printf("\nSearching for song by title: Bohemian Rhapsody\n");
    search_by_title("Bohemian Rhapsody");

    // Search for a song by artist
    printf("\nSearching for songs by artist: The Beatles\n");
    search_by_artist("The Beatles");

    return 0;
}
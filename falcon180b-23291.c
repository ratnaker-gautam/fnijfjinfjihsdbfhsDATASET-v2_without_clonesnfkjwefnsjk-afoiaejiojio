//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of songs that can be stored in the library
#define MAX_SONGS 100

// Define the structure for a song
typedef struct {
    char title[50];
    char artist[50];
    int duration;
} song;

// Declare the library as a global variable
song library[MAX_SONGS];
int song_count = 0;

// Function to add a song to the library
void add_song(char* title, char* artist, int duration) {
    song new_song;
    strcpy(new_song.title, title);
    strcpy(new_song.artist, artist);
    new_song.duration = duration;
    library[song_count++] = new_song;
}

// Function to display the library
void display_library() {
    printf("Library:\n");
    for (int i = 0; i < song_count; i++) {
        printf("%d. %s - %s (%d seconds)\n", i+1, library[i].title, library[i].artist, library[i].duration);
    }
}

// Function to search for a song by title
int search_song_by_title(char* title) {
    for (int i = 0; i < song_count; i++) {
        if (strcmp(library[i].title, title) == 0) {
            return i+1;
        }
    }
    return -1;
}

// Function to search for a song by artist
int search_song_by_artist(char* artist) {
    for (int i = 0; i < song_count; i++) {
        if (strcmp(library[i].artist, artist) == 0) {
            return i+1;
        }
    }
    return -1;
}

// Function to play a song
void play_song(int song_index) {
    printf("Playing %s by %s (%d seconds)\n", library[song_index-1].title, library[song_index-1].artist, library[song_index-1].duration);
}

// Main function
int main() {
    add_song("Bohemian Rhapsody", "Queen", 183);
    add_song("Stairway to Heaven", "Led Zeppelin", 426);
    add_song("Imagine", "John Lennon", 142);
    add_song("Smells Like Teen Spirit", "Nirvana", 171);
    add_song("November Rain", "Guns N' Roses", 659);

    display_library();

    int song_index = search_song_by_title("Bohemian Rhapsody");
    if (song_index!= -1) {
        play_song(song_index);
    }

    song_index = search_song_by_artist("John Lennon");
    if (song_index!= -1) {
        play_song(song_index);
    }

    return 0;
}
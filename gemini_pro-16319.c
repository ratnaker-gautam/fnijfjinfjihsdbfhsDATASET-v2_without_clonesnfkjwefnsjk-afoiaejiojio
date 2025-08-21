//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: innovative
// Symphony - A Comprehensive C Music Library Management System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Song {
    char title[100];
    char artist[100];
    char genre[50];
    int duration;
} Song;

Song library[100];  // Assuming a maximum library size of 100 songs
int num_songs = 0;  // Number of songs currently in the library

// Function to add a new song to the library
void add_song(char *title, char *artist, char *genre, int duration) {
    strcpy(library[num_songs].title, title);
    strcpy(library[num_songs].artist, artist);
    strcpy(library[num_songs].genre, genre);
    library[num_songs].duration = duration;
    num_songs++;
}

// Function to search for a song by title
int search_by_title(char *title) {
    for (int i = 0; i < num_songs; i++) {
        if (strcmp(library[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the details of a song
void print_song(Song song) {
    printf("Title: %s\n", song.title);
    printf("Artist: %s\n", song.artist);
    printf("Genre: %s\n", song.genre);
    printf("Duration: %d seconds\n", song.duration);
    printf("\n");
}

// Main function - The conductor of the symphony!
int main() {

    // Let's fill our library with some masterpieces:
    add_song("Symphony No. 9", "Beethoven", "Classical", 1050);
    add_song("Bohemian Rhapsody", "Queen", "Rock", 547);
    add_song("Strawberry Fields Forever", "The Beatles", "Psychedelic", 406);
    add_song("Clair de Lune", "Debussy", "Classical", 476);
    add_song("Stairway to Heaven", "Led Zeppelin", "Rock", 480);

    // A user might want to search for a specific melody:
    char search_title[100];
    printf("Enter the title of the song you're searching for: ");
    scanf("%s", search_title);

    // Let's find the song and unleash its beauty:
    int result = search_by_title(search_title);
    if (result != -1) {
        print_song(library[result]);
    } else {
        printf("Sorry, that song is not in the library.\n");
    }

    return 0;
}
//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SONGS 50

typedef struct {
    char title[50];
    char artist[50];
    int duration;
} Song;

Song library[MAX_SONGS];
int count = 0;

// Function prototypes
void addSong(char* title, char* artist, int duration);
void removeSong(char* title);
Song* findSong(char* title);

// Add a song to the library
void addSong(char* title, char* artist, int duration) {
    if (count < MAX_SONGS) {
        strcpy(library[count].title, title);
        strcpy(library[count].artist, artist);
        library[count].duration = duration;
        count++;
        printf("Song '%s' by %s added to the library.\n", title, artist);
    } else {
        printf("Library is full.\n");
    }
}

// Remove a song from the library
void removeSong(char* title) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(library[i].title, title) == 0) {
            for (int j = i; j < count - 1; j++) {
                library[j] = library[j+1];
            }
            count--;
            printf("Song '%s' by %s removed from the library.\n", title, title);
            break;
        }
    }
    if (i == count) {
        printf("Song not found in the library.\n");
    }
}

// Search a song in the library
Song* findSong(char* title) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(library[i].title, title) == 0) {
            printf("Found song '%s' by %s. Duration: %d seconds.\n", title, library[i].artist, library[i].duration);
            return &library[i];
        }
    }
    printf("Song not found in the library.\n");
    return NULL;
}

// Main program
int main() {
    // Create an empty library
    printf("Initializing empty music library...\n");

    // Add some songs to the library
    addSong("Love Me Tender", "Elvis Presley", 182);
    addSong("My Heart Will Go On", "Celine Dion", 212);
    addSong("The Power of Love", "Celine Dion & Peabo Bryson", 231);
    addSong("Endless Love", "Diana Ross & Lionel Richie", 368);

    // Search for a song in the library
    printf("Searching for song 'My Heart Will Go On'...\n");
    Song* song = findSong("My Heart Will Go On");
    if (song != NULL) {
        printf("Found song!\n");
    }

    // Remove a song from the library
    printf("Removing song 'The Power of Love' from the library...\n");
    removeSong("The Power of Love");

    return 0;
}
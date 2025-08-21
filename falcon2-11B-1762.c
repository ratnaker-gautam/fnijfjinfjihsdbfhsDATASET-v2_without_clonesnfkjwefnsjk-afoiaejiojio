//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: medieval
// This is a unique C Music Library Management System example program in a medieval style.
// It allows users to add, delete, and search for music tracks in a library.
// The program also keeps track of the number of plays for each track.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a music track
struct Track {
    char title[50];
    char artist[50];
    int plays;
};

// Function to add a new track to the library
void addTrack(struct Track* library, int size, char* title, char* artist) {
    int index = size - 1;

    // Check if the library is full
    if (index >= 0) {
        printf("Library is full!\n");
        return;
    }

    // Copy the title and artist strings into the track structure
    strcpy(library[index].title, title);
    strcpy(library[index].artist, artist);
    library[index].plays = 0;

    // Print the newly added track
    printf("Added %s by %s to the library.\n", library[index].title, library[index].artist);
}

// Function to delete a track from the library
void deleteTrack(struct Track* library, int size, char* title) {
    int index = 0;

    // Search for the track in the library
    while (index < size && strcmp(library[index].title, title)!= 0) {
        index++;
    }

    // Check if the track was found
    if (index >= size) {
        printf("Track %s not found in the library.\n", title);
        return;
    }

    // Delete the track from the library
    for (int i = index; i < size - 1; i++) {
        library[i] = library[i + 1];
    }

    // Print the deleted track
    printf("Deleted %s by %s from the library.\n", library[index].title, library[index].artist);
}

// Function to search for a track in the library
int searchTrack(struct Track* library, int size, char* title) {
    int index = 0;

    // Search for the track in the library
    while (index < size && strcmp(library[index].title, title)!= 0) {
        index++;
    }

    // Check if the track was found
    if (index >= size) {
        printf("Track %s not found in the library.\n", title);
        return 0;
    }

    // Print the track information
    printf("Found %s by %s in the library.\n", library[index].title, library[index].artist);
    return 1;
}

// Function to increment the plays for a track
void incrementPlays(struct Track* library, int size, char* title) {
    int index = 0;

    // Search for the track in the library
    while (index < size && strcmp(library[index].title, title)!= 0) {
        index++;
    }

    // Check if the track was found
    if (index >= size) {
        printf("Track %s not found in the library.\n", title);
        return;
    }

    // Increment the plays count
    library[index].plays++;

    // Print the updated track information
    printf("Track %s by %s now has %d plays.\n", library[index].title, library[index].artist, library[index].plays);
}

// Function to print the entire library
void printLibrary(struct Track* library, int size) {
    int index = 0;

    // Print the track information
    while (index < size) {
        printf("Title: %s\n", library[index].title);
        printf("Artist: %s\n", library[index].artist);
        printf("Plays: %d\n", library[index].plays);
        index++;
    }
}

// Main function
int main() {
    struct Track library[10];

    // Initialize the library with some tracks
    addTrack(library, 10, "The Holy Grail", "Monty Python");
    addTrack(library, 10, "The Dread Pirate Roberts", "Monty Python");
    addTrack(library, 10, "Brave Sir Robin", "Monty Python");

    // Search for a track in the library
    searchTrack(library, 10, "The Dread Pirate Roberts");

    // Delete a track from the library
    deleteTrack(library, 10, "Brave Sir Robin");

    // Print the entire library
    printLibrary(library, 10);

    return 0;
}
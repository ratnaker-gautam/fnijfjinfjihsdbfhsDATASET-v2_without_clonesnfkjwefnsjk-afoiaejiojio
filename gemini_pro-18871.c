//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of albums in the library
#define MAX_ALBUMS 100

// Define the structure of an album
typedef struct album {
    char title[50];
    char artist[50];
    int year;
    int tracks;
} album;

// Define the library of albums
album library[MAX_ALBUMS];

// Define the number of albums in the library
int num_albums = 0;

// Function to add an album to the library
void add_album(char *title, char *artist, int year, int tracks) {
    // Check if the library is full
    if (num_albums >= MAX_ALBUMS) {
        printf("The library is full!\n");
        return;
    }

    // Copy the album information into the library
    strcpy(library[num_albums].title, title);
    strcpy(library[num_albums].artist, artist);
    library[num_albums].year = year;
    library[num_albums].tracks = tracks;

    // Increment the number of albums in the library
    num_albums++;
}

// Function to print the library of albums
void print_library() {
    // Loop through the albums in the library
    for (int i = 0; i < num_albums; i++) {
        // Print the album information
        printf("%s by %s (%d) - %d tracks\n", library[i].title, library[i].artist, library[i].year, library[i].tracks);
    }
}

// Function to search for an album by title
album *search_album(char *title) {
    // Loop through the albums in the library
    for (int i = 0; i < num_albums; i++) {
        // Check if the album title matches the search term
        if (strcmp(library[i].title, title) == 0) {
            // Return the album pointer
            return &library[i];
        }
    }

    // Return NULL if the album is not found
    return NULL;
}

// Function to delete an album from the library
void delete_album(char *title) {
    // Find the album by title
    album *album = search_album(title);

    // Check if the album was found
    if (album == NULL) {
        printf("Album not found!\n");
        return;
    }

    // Shift the albums after the deleted album to fill the gap
    for (int i = album - library; i < num_albums - 1; i++) {
        library[i] = library[i + 1];
    }

    // Decrement the number of albums in the library
    num_albums--;
}

// Function to main()
int main() {
    // Add some albums to the library
    add_album("Dark Side of the Moon", "Pink Floyd", 1973, 10);
    add_album("Sgt. Pepper's Lonely Hearts Club Band", "The Beatles", 1967, 13);
    add_album("Thriller", "Michael Jackson", 1982, 9);
    add_album("The Wall", "Pink Floyd", 1979, 26);
    add_album("Abbey Road", "The Beatles", 1969, 17);

    // Print the library of albums
    printf("Library of albums:\n");
    print_library();

    // Search for an album by title
    album *album = search_album("Thriller");

    // Check if the album was found
    if (album != NULL) {
        printf("Found album: %s by %s (%d) - %d tracks\n", album->title, album->artist, album->year, album->tracks);
    } else {
        printf("Album not found!\n");
    }

    // Delete an album from the library
    delete_album("Sgt. Pepper's Lonely Hearts Club Band");

    // Print the library of albums
    printf("Library of albums after deletion:\n");
    print_library();

    return 0;
}
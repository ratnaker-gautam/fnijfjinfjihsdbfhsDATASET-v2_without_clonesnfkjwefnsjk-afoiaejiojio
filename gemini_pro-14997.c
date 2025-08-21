//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a music library entry
typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
} MusicEntry;

// Define the maximum number of entries in the library
#define MAX_ENTRIES 100

// Create an array to store the music library entries
MusicEntry library[MAX_ENTRIES];

// Define the current number of entries in the library
int num_entries = 0;

// Function to add a new entry to the library
void add_entry(char *title, char *artist, char *album, int year) {
    // Check if the library is full
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Library is full.\n");
        return;
    }

    // Copy the new entry into the library
    strcpy(library[num_entries].title, title);
    strcpy(library[num_entries].artist, artist);
    strcpy(library[num_entries].album, album);
    library[num_entries].year = year;

    // Increment the number of entries in the library
    num_entries++;
}

// Function to print the library
void print_library() {
    // Loop through the library and print each entry
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s - %s (%d)\n", library[i].title, library[i].artist, library[i].album, library[i].year);
    }
}

// Function to search the library for a given title
int search_library(char *title) {
    // Loop through the library and search for the given title
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(library[i].title, title) == 0) {
            return i;
        }
    }

    // Return -1 if the title was not found
    return -1;
}

// Function to delete an entry from the library
void delete_entry(int index) {
    // Check if the index is valid
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid index.\n");
        return;
    }

    // Shift the entries after the deleted entry to the left
    for (int i = index; i < num_entries - 1; i++) {
        library[i] = library[i + 1];
    }

    // Decrement the number of entries in the library
    num_entries--;
}

// Main function
int main() {
    // Add some entries to the library
    add_entry("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975);
    add_entry("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971);
    add_entry("Hotel California", "Eagles", "Hotel California", 1976);
    add_entry("Thriller", "Michael Jackson", "Thriller", 1982);
    add_entry("Imagine", "John Lennon", "Imagine", 1971);

    // Print the library
    print_library();

    // Search the library for a given title
    int index = search_library("Bohemian Rhapsody");

    // Delete the entry at the given index
    if (index != -1) {
        delete_entry(index);
    }

    // Print the library again
    print_library();

    return 0;
}
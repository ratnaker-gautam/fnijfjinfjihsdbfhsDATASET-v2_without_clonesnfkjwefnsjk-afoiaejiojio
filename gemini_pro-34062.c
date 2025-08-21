//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a music library entry
typedef struct MusicLibraryEntry {
    char artist[50];
    char album[50];
    char song[50];
    int year;
    int trackNumber;
} MusicLibraryEntry;

// Define the maximum number of entries in the music library
#define MAX_ENTRIES 100

// Create an array of music library entries
MusicLibraryEntry library[MAX_ENTRIES];

// Initialize the number of entries in the music library to 0
int numEntries = 0;

// Function to add a new entry to the music library
void addEntry(char *artist, char *album, char *song, int year, int trackNumber) {
    // Check if the music library is full
    if (numEntries == MAX_ENTRIES) {
        printf("The music library is full. Cannot add any more entries.\n");
        return;
    }

    // Copy the artist, album, song, year, and track number into the new entry
    strcpy(library[numEntries].artist, artist);
    strcpy(library[numEntries].album, album);
    strcpy(library[numEntries].song, song);
    library[numEntries].year = year;
    library[numEntries].trackNumber = trackNumber;

    // Increment the number of entries in the music library
    numEntries++;
}

// Function to print the music library
void printLibrary() {
    // Loop through the music library entries and print each one
    for (int i = 0; i < numEntries; i++) {
        printf("%s - %s - %s - %d - %d\n", 
            library[i].artist, library[i].album, library[i].song, library[i].year, library[i].trackNumber);
    }
}

// Function to search the music library for a given artist
void searchByArtist(char *artist) {
    // Loop through the music library entries and print each one that matches the given artist
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(library[i].artist, artist) == 0) {
            printf("%s - %s - %s - %d - %d\n", 
                library[i].artist, library[i].album, library[i].song, library[i].year, library[i].trackNumber);
        }
    }
}

// Function to search the music library for a given album
void searchByAlbum(char *album) {
    // Loop through the music library entries and print each one that matches the given album
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(library[i].album, album) == 0) {
            printf("%s - %s - %s - %d - %d\n", 
                library[i].artist, library[i].album, library[i].song, library[i].year, library[i].trackNumber);
        }
    }
}

// Function to search the music library for a given song
void searchBySong(char *song) {
    // Loop through the music library entries and print each one that matches the given song
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(library[i].song, song) == 0) {
            printf("%s - %s - %s - %d - %d\n", 
                library[i].artist, library[i].album, library[i].song, library[i].year, library[i].trackNumber);
        }
    }
}

// Function to search the music library for a given year
void searchByYear(int year) {
    // Loop through the music library entries and print each one that matches the given year
    for (int i = 0; i < numEntries; i++) {
        if (library[i].year == year) {
            printf("%s - %s - %s - %d - %d\n", 
                library[i].artist, library[i].album, library[i].song, library[i].year, library[i].trackNumber);
        }
    }
}

// Function to search the music library for a given track number
void searchByTrackNumber(int trackNumber) {
    // Loop through the music library entries and print each one that matches the given track number
    for (int i = 0; i < numEntries; i++) {
        if (library[i].trackNumber == trackNumber) {
            printf("%s - %s - %s - %d - %d\n", 
                library[i].artist, library[i].album, library[i].song, library[i].year, library[i].trackNumber);
        }
    }
}

// Function to delete an entry from the music library
void deleteEntry(char *artist, char *album, char *song) {
    // Loop through the music library entries and find the one that matches the given artist, album, and song
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(library[i].artist, artist) == 0 && strcmp(library[i].album, album) == 0 && strcmp(library[i].song, song) == 0) {
            // Shift all the entries after the one to be deleted one position to the left
            for (int j = i; j < numEntries - 1; j++) {
                library[j] = library[j + 1];
            }

            // Decrement the number of entries in the music library
            numEntries--;

            // Return from the function
            return;
        }
    }

    // If the entry was not found, print an error message
    printf("The entry was not found. Cannot delete it.\n");
}

// Main function
int main() {
    // Add some sample entries to the music library
    addEntry("The Beatles", "Abbey Road", "Come Together", 1969, 1);
    addEntry("The Rolling Stones", "Sticky Fingers", "Brown Sugar", 1971, 1);
    addEntry("Led Zeppelin", "IV", "Black Dog", 1971, 4);
    addEntry("Pink Floyd", "The Dark Side of the Moon", "Time", 1973, 4);
    addEntry("Queen", "A Night at the Opera", "Bohemian Rhapsody", 1975, 1);

    // Print the music library
    printLibrary();

    // Search the music library for a given artist
    printf("\nSearching for artist: The Beatles\n");
    searchByArtist("The Beatles");

    // Search the music library for a given album
    printf("\nSearching for album: Sticky Fingers\n");
    searchByAlbum("Sticky Fingers");

    // Search the music library for a given song
    printf("\nSearching for song: Black Dog\n");
    searchBySong("Black Dog");

    // Search the music library for a given year
    printf("\nSearching for year: 1973\n");
    searchByYear(1973);

    // Search the music library for a given track number
    printf("\nSearching for track number: 4\n");
    searchByTrackNumber(4);

    // Delete an entry from the music library
    printf("\nDeleting entry: The Beatles - Abbey Road - Come Together\n");
    deleteEntry("The Beatles", "Abbey Road", "Come Together");

    // Print the music library again
    printf("\nMusic library after deleting the entry:\n");
    printLibrary();

    return 0;
}
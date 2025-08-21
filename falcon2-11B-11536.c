//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: surprised
#include <stdio.h>
#include <string.h>

// Define a structure to represent a song
typedef struct {
    char title[100];
    char artist[100];
    int year;
} Song;

// Define a structure to represent a library
typedef struct {
    int num_songs;
    Song songs[100];
} Library;

// Function to print the library
void printLibrary(Library *lib) {
    printf("Library:\n");
    printf("Number of Songs: %d\n", lib->num_songs);
    for (int i = 0; i < lib->num_songs; i++) {
        printf("Song %d:\n", i+1);
        printf("Title: %s\n", lib->songs[i].title);
        printf("Artist: %s\n", lib->songs[i].artist);
        printf("Year: %d\n\n", lib->songs[i].year);
    }
}

// Function to add a song to the library
void addSong(Library *lib, char title[100], char artist[100], int year) {
    lib->num_songs++;
    strcpy(lib->songs[lib->num_songs-1].title, title);
    strcpy(lib->songs[lib->num_songs-1].artist, artist);
    lib->songs[lib->num_songs-1].year = year;
}

// Function to remove a song from the library
void removeSong(Library *lib, int index) {
    for (int i = index; i < lib->num_songs-1; i++) {
        lib->songs[i] = lib->songs[i+1];
    }
    lib->num_songs--;
}

// Function to update a song in the library
void updateSong(Library *lib, int index, char title[100], char artist[100], int year) {
    strcpy(lib->songs[index].title, title);
    strcpy(lib->songs[index].artist, artist);
    lib->songs[index].year = year;
}

int main() {
    // Create a library
    Library myLib;
    myLib.num_songs = 0;

    // Add some songs to the library
    addSong(&myLib, "Bohemian Rhapsody", "Queen", 1975);
    addSong(&myLib, "Stairway to Heaven", "Led Zeppelin", 1971);
    addSong(&myLib, "Hotel California", "Eagles", 1976);

    // Print the library
    printf("Library:\n");
    printLibrary(&myLib);

    // Remove a song from the library
    removeSong(&myLib, 2);

    // Print the updated library
    printf("\nLibrary (after removing a song):\n");
    printLibrary(&myLib);

    // Update a song in the library
    updateSong(&myLib, 1, "Another One Bites the Dust", "Queen", 1980);

    // Print the updated library
    printf("\nLibrary (after updating a song):\n");
    printLibrary(&myLib);

    return 0;
}
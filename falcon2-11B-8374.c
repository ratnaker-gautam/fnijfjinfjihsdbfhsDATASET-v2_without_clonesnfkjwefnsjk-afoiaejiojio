//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a music file
typedef struct {
    char name[50];
    char artist[50];
    char album[50];
    char genre[50];
} MusicFile;

// Define the structure for the music library
typedef struct {
    char libraryName[50];
    int numFiles;
    MusicFile* files;
} MusicLibrary;

// Function to add a new music file to the library
void addFileToLibrary(MusicLibrary* library, const char* name, const char* artist, const char* album, const char* genre) {
    if (library->numFiles == library->files) {
        library->files = (MusicFile*)realloc(library->files, (library->numFiles+1)*sizeof(MusicFile));
    }
    strcpy(library->files[library->numFiles].name, name);
    strcpy(library->files[library->numFiles].artist, artist);
    strcpy(library->files[library->numFiles].album, album);
    strcpy(library->files[library->numFiles].genre, genre);
    library->numFiles++;
}

// Function to remove a music file from the library
void removeFileFromLibrary(MusicLibrary* library, const char* name) {
    for (int i = 0; i < library->numFiles; i++) {
        if (strcmp(library->files[i].name, name) == 0) {
            for (int j = i; j < library->numFiles-1; j++) {
                library->files[j] = library->files[j+1];
            }
            library->numFiles--;
            return;
        }
    }
}

// Function to search for a music file in the library
void searchFileInLibrary(MusicLibrary* library, const char* name) {
    for (int i = 0; i < library->numFiles; i++) {
        if (strcmp(library->files[i].name, name) == 0) {
            printf("Name: %s\nArtist: %s\nAlbum: %s\nGenre: %s\n", library->files[i].name, library->files[i].artist, library->files[i].album, library->files[i].genre);
            return;
        }
    }
    printf("File not found\n");
}

// Function to display the entire music library
void displayLibrary(MusicLibrary* library) {
    printf("Music Library: %s\n", library->libraryName);
    printf("Number of files: %d\n", library->numFiles);
    for (int i = 0; i < library->numFiles; i++) {
        printf("File %d: %s by %s (%s)\n", i+1, library->files[i].name, library->files[i].artist, library->files[i].genre);
    }
}

int main() {
    MusicLibrary library;
    strcpy(library.libraryName, "My Music Library");

    // Add some music files to the library
    addFileToLibrary(&library, "Song 1", "Artist 1", "Album 1", "Genre 1");
    addFileToLibrary(&library, "Song 2", "Artist 2", "Album 2", "Genre 2");
    addFileToLibrary(&library, "Song 3", "Artist 3", "Album 3", "Genre 3");

    // Display the music library
    displayLibrary(&library);

    // Search for a music file in the library
    searchFileInLibrary(&library, "Song 1");

    // Remove a music file from the library
    removeFileFromLibrary(&library, "Song 2");

    // Display the music library again
    displayLibrary(&library);

    return 0;
}
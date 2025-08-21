//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50
#define MAX_ARTIST_LENGTH 50
#define MAX_YEAR_LENGTH 4

// Define data structures
typedef struct {
    char name[MAX_NAME_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    int year;
} Album;

typedef struct {
    Album albums[MAX_ITEMS];
    int num_albums;
} MusicLibrary;

// Function prototypes
void initialize_library(MusicLibrary *library);
void add_album(MusicLibrary *library, char *name, char *artist, int year);
void display_library(MusicLibrary *library);
void search_album(MusicLibrary *library, char *name, char *artist);
void update_album(MusicLibrary *library, int index, char *name, char *artist, int year);
void delete_album(MusicLibrary *library, int index);
void exit_program(MusicLibrary *library);

int main() {
    // Initialize the music library
    MusicLibrary library;
    initialize_library(&library);

    // Add albums to the library
    add_album(&library, "Thriller", "Michael Jackson", 1982);
    add_album(&library, "Back in Black", "AC/DC", 1980);
    add_album(&library, "Rumours", "Fleetwood Mac", 1977);

    // Display the library
    display_library(&library);

    // Search for an album
    search_album(&library, "Back in Black", "AC/DC");

    // Update an album
    update_album(&library, 1, "Back in Black", "AC/DC", 1980);

    // Delete an album
    delete_album(&library, 1);

    // Exit the program
    exit_program(&library);

    return 0;
}

// Function definitions
void initialize_library(MusicLibrary *library) {
    library->num_albums = 0;
}

void add_album(MusicLibrary *library, char *name, char *artist, int year) {
    if (library->num_albums >= MAX_ITEMS) {
        printf("Library is full! Cannot add more albums.\n");
        return;
    }

    if (strlen(name) > MAX_NAME_LENGTH) {
        printf("Album name too long! Maximum length is %d characters.\n", MAX_NAME_LENGTH);
        return;
    }

    if (strlen(artist) > MAX_ARTIST_LENGTH) {
        printf("Artist name too long! Maximum length is %d characters.\n", MAX_ARTIST_LENGTH);
        return;
    }

    if (year > 9999 || year < 0) {
        printf("Invalid year! Year must be between 0 and 9999.\n");
        return;
    }

    Album album;
    strcpy(album.name, name);
    strcpy(album.artist, artist);
    album.year = year;

    library->albums[library->num_albums] = album;
    library->num_albums++;
}

void display_library(MusicLibrary *library) {
    printf("Music Library\n---------------------------\n");
    printf("Number of albums: %d\n", library->num_albums);
    printf("---------------------------\n");

    for (int i = 0; i < library->num_albums; i++) {
        printf("Album %d:\n", i + 1);
        printf("Name: %s\n", library->albums[i].name);
        printf("Artist: %s\n", library->albums[i].artist);
        printf("Year: %d\n", library->albums[i].year);
        printf("---------------------------\n");
    }
}

void search_album(MusicLibrary *library, char *name, char *artist) {
    for (int i = 0; i < library->num_albums; i++) {
        if (strcmp(library->albums[i].name, name) == 0 && strcmp(library->albums[i].artist, artist) == 0) {
            printf("Album found!\n");
            printf("Name: %s\n", library->albums[i].name);
            printf("Artist: %s\n", library->albums[i].artist);
            printf("Year: %d\n", library->albums[i].year);
            printf("---------------------------\n");
        }
    }
}

void update_album(MusicLibrary *library, int index, char *name, char *artist, int year) {
    if (index < 0 || index >= library->num_albums) {
        printf("Invalid album index! Index must be between 0 and %d.\n", library->num_albums - 1);
        return;
    }

    if (strlen(name) > MAX_NAME_LENGTH) {
        printf("Album name too long! Maximum length is %d characters.\n", MAX_NAME_LENGTH);
        return;
    }

    if (strlen(artist) > MAX_ARTIST_LENGTH) {
        printf("Artist name too long! Maximum length is %d characters.\n", MAX_ARTIST_LENGTH);
        return;
    }

    if (year > 9999 || year < 0) {
        printf("Invalid year! Year must be between 0 and 9999.\n");
        return;
    }

    Album album;
    strcpy(album.name, name);
    strcpy(album.artist, artist);
    album.year = year;

    library->albums[index] = album;
}

void delete_album(MusicLibrary *library, int index) {
    if (index < 0 || index >= library->num_albums) {
        printf("Invalid album index! Index must be between 0 and %d.\n", library->num_albums - 1);
        return;
    }

    for (int i = index; i < library->num_albums - 1; i++) {
        library->albums[i] = library->albums[i + 1];
    }

    library->num_albums--;
}

void exit_program(MusicLibrary *library) {
    printf("Exiting program...\n");
}
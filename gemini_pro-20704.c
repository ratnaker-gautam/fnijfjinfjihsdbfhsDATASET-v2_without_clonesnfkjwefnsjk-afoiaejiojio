//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct MusicLibrary {
    char *name;
    char *artist;
    char *album;
    int year;
    int num_tracks;
    char **tracks;
};

struct MusicLibrary *create_music_library(char *name, char *artist, char *album, int year, int num_tracks, char **tracks) {
    struct MusicLibrary *library = malloc(sizeof(struct MusicLibrary));
    library->name = malloc(strlen(name) + 1);
    strcpy(library->name, name);
    library->artist = malloc(strlen(artist) + 1);
    strcpy(library->artist, artist);
    library->album = malloc(strlen(album) + 1);
    strcpy(library->album, album);
    library->year = year;
    library->num_tracks = num_tracks;
    library->tracks = malloc(num_tracks * sizeof(char *));
    for (int i = 0; i < num_tracks; i++) {
        library->tracks[i] = malloc(strlen(tracks[i]) + 1);
        strcpy(library->tracks[i], tracks[i]);
    }
    return library;
}

void print_music_library(struct MusicLibrary *library) {
    printf("Name: %s\n", library->name);
    printf("Artist: %s\n", library->artist);
    printf("Album: %s\n", library->album);
    printf("Year: %d\n", library->year);
    printf("Number of tracks: %d\n", library->num_tracks);
    printf("Tracks:\n");
    for (int i = 0; i < library->num_tracks; i++) {
        printf(" - %s\n", library->tracks[i]);
    }
}

int main() {
    // Create a new music library
    struct MusicLibrary *library = create_music_library("Dark Side of the Moon", "Pink Floyd", "Pink Floyd", 1973, 10, (char *[]){
        "Speak to Me",
        "Breathe",
        "On the Run",
        "Time",
        "The Great Gig in the Sky",
        "Money",
        "Us and Them",
        "Any Colour You Like",
        "Brain Damage",
        "Eclipse"
    });

    // Print the music library
    print_music_library(library);

    // Free the memory allocated for the music library
    free(library->name);
    free(library->artist);
    free(library->album);
    for (int i = 0; i < library->num_tracks; i++) {
        free(library->tracks[i]);
    }
    free(library->tracks);
    free(library);

    return 0;
}
//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of songs and artists
#define MAX_SONGS 100
#define MAX_ARTISTS 10

// Define the song structure
typedef struct Song {
    char title[50];
    char artist[50];
    int year;
    int duration;
} Song;

// Define the artist structure
typedef struct Artist {
    char name[50];
    int num_songs;
    Song songs[MAX_SONGS];
} Artist;

// Define the library structure
typedef struct Library {
    int num_artists;
    Artist artists[MAX_ARTISTS];
} Library;

// Create a new library
Library* create_library() {
    Library* library = malloc(sizeof(Library));
    library->num_artists = 0;
    return library;
}

// Add a new artist to the library
void add_artist(Library* library, Artist artist) {
    library->artists[library->num_artists] = artist;
    library->num_artists++;
}

// Add a new song to an artist
void add_song(Artist* artist, Song song) {
    artist->songs[artist->num_songs] = song;
    artist->num_songs++;
}

// Print the library
void print_library(Library* library) {
    for (int i = 0; i < library->num_artists; i++) {
        Artist artist = library->artists[i];
        printf("Artist: %s\n", artist.name);
        for (int j = 0; j < artist.num_songs; j++) {
            Song song = artist.songs[j];
            printf("\tTitle: %s\n", song.title);
            printf("\tArtist: %s\n", song.artist);
            printf("\tYear: %d\n", song.year);
            printf("\tDuration: %d\n", song.duration);
        }
    }
}

// Free the memory allocated for the library
void free_library(Library* library) {
    for (int i = 0; i < library->num_artists; i++) {
        free(library->artists[i].songs);
    }
    free(library);
}

// Main function
int main() {
    // Create a new library
    Library* library = create_library();

    // Add some artists to the library
    Artist artist1 = {
        .name = "The Beatles",
        .num_songs = 0,
    };
    add_artist(library, artist1);

    Artist artist2 = {
        .name = "The Rolling Stones",
        .num_songs = 0,
    };
    add_artist(library, artist2);

    // Add some songs to the artists
    Song song1 = {
        .title = "Yesterday",
        .artist = "The Beatles",
        .year = 1965,
        .duration = 200,
    };
    add_song(&artist1, song1);

    Song song2 = {
        .title = "(I Can't Get No) Satisfaction",
        .artist = "The Rolling Stones",
        .year = 1965,
        .duration = 300,
    };
    add_song(&artist2, song2);

    // Print the library
    print_library(library);

    // Free the memory allocated for the library
    free_library(library);

    return 0;
}
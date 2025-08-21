//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ALBUMS 100
#define MAX_ARTISTS 100

// Structure to represent a song
typedef struct Song {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track;
} Song;

// Structure to represent an album
typedef struct Album {
    char title[50];
    char artist[50];
    int year;
    int num_songs;
    Song songs[MAX_SONGS];
} Album;

// Structure to represent an artist
typedef struct Artist {
    char name[50];
    int num_albums;
    Album albums[MAX_ALBUMS];
} Artist;

// Array of songs, albums, and artists
Song songs[MAX_SONGS];
Album albums[MAX_ALBUMS];
Artist artists[MAX_ARTISTS];

// Current number of songs, albums, and artists
int num_songs = 0;
int num_albums = 0;
int num_artists = 0;

// Function to add a song
void add_song(char *title, char *artist, char *album, int year, int track) {
    // Create a new song
    Song song;
    strcpy(song.title, title);
    strcpy(song.artist, artist);
    strcpy(song.album, album);
    song.year = year;
    song.track = track;

    // Add the song to the array of songs
    songs[num_songs++] = song;
}

// Function to add an album
void add_album(char *title, char *artist, int year) {
    // Create a new album
    Album album;
    strcpy(album.title, title);
    strcpy(album.artist, artist);
    album.year = year;
    album.num_songs = 0;

    // Add the album to the array of albums
    albums[num_albums++] = album;
}

// Function to add an artist
void add_artist(char *name) {
    // Create a new artist
    Artist artist;
    strcpy(artist.name, name);
    artist.num_albums = 0;

    // Add the artist to the array of artists
    artists[num_artists++] = artist;
}

// Function to print the library
void print_library() {
    // Print the songs
    printf("Songs:\n");
    for (int i = 0; i < num_songs; i++) {
        printf("  %s by %s from the album %s (%d)\n", songs[i].title, songs[i].artist, songs[i].album, songs[i].year);
    }

    // Print the albums
    printf("Albums:\n");
    for (int i = 0; i < num_albums; i++) {
        printf("  %s by %s (%d)\n", albums[i].title, albums[i].artist, albums[i].year);
    }

    // Print the artists
    printf("Artists:\n");
    for (int i = 0; i < num_artists; i++) {
        printf("  %s\n", artists[i].name);
    }
}

// Main function
int main() {
    // Add some songs, albums, and artists
    add_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1);
    add_song("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 1);
    add_song("Hotel California", "Eagles", "Hotel California", 1976, 1);
    add_song("Imagine", "John Lennon", "Imagine", 1971, 1);
    add_song("Like a Rolling Stone", "Bob Dylan", "Highway 61 Revisited", 1965, 1);

    add_album("A Night at the Opera", "Queen", 1975);
    add_album("Led Zeppelin IV", "Led Zeppelin", 1971);
    add_album("Hotel California", "Eagles", 1976);
    add_album("Imagine", "John Lennon", 1971);
    add_album("Highway 61 Revisited", "Bob Dylan", 1965);

    add_artist("Queen");
    add_artist("Led Zeppelin");
    add_artist("Eagles");
    add_artist("John Lennon");
    add_artist("Bob Dylan");

    // Print the library
    print_library();

    return 0;
}
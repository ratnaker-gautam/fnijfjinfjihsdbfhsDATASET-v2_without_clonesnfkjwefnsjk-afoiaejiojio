//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ALBUMS 100
#define MAX_ARTISTS 100

// Structure to represent a song
typedef struct song {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track_number;
} song_t;

// Structure to represent an album
typedef struct album {
    char title[50];
    char artist[50];
    int year;
    song_t songs[MAX_SONGS];
    int num_songs;
} album_t;

// Structure to represent an artist
typedef struct artist {
    char name[50];
    album_t albums[MAX_ALBUMS];
    int num_albums;
} artist_t;

// Function to create a new song
song_t *create_song(char *title, char *artist, char *album, int year, int track_number) {
    song_t *song = malloc(sizeof(song_t));
    strcpy(song->title, title);
    strcpy(song->artist, artist);
    strcpy(song->album, album);
    song->year = year;
    song->track_number = track_number;
    return song;
}

// Function to create a new album
album_t *create_album(char *title, char *artist, int year) {
    album_t *album = malloc(sizeof(album_t));
    strcpy(album->title, title);
    strcpy(album->artist, artist);
    album->year = year;
    album->num_songs = 0;
    return album;
}

// Function to create a new artist
artist_t *create_artist(char *name) {
    artist_t *artist = malloc(sizeof(artist_t));
    strcpy(artist->name, name);
    artist->num_albums = 0;
    return artist;
}

// Function to add a song to an album
void add_song_to_album(album_t *album, song_t *song) {
    album->songs[album->num_songs] = *song;
    album->num_songs++;
}

// Function to add an album to an artist
void add_album_to_artist(artist_t *artist, album_t *album) {
    artist->albums[artist->num_albums] = *album;
    artist->num_albums++;
}

// Function to print the details of a song
void print_song(song_t *song) {
    printf("Title: %s\n", song->title);
    printf("Artist: %s\n", song->artist);
    printf("Album: %s\n", song->album);
    printf("Year: %d\n", song->year);
    printf("Track Number: %d\n\n", song->track_number);
}

// Function to print the details of an album
void print_album(album_t *album) {
    printf("Title: %s\n", album->title);
    printf("Artist: %s\n", album->artist);
    printf("Year: %d\n\n", album->year);
    for (int i = 0; i < album->num_songs; i++) {
        print_song(&album->songs[i]);
    }
}

// Function to print the details of an artist
void print_artist(artist_t *artist) {
    printf("Name: %s\n\n", artist->name);
    for (int i = 0; i < artist->num_albums; i++) {
        print_album(&artist->albums[i]);
    }
}

// Main function
int main() {
    // Create some songs
    song_t *song1 = create_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1);
    song_t *song2 = create_song("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 4);
    song_t *song3 = create_song("Hotel California", "Eagles", "Hotel California", 1976, 3);
    song_t *song4 = create_song("Imagine", "John Lennon", "Imagine", 1971, 1);
    song_t *song5 = create_song("I Want to Break Free", "Queen", "The Works", 1984, 2);

    // Create some albums
    album_t *album1 = create_album("A Night at the Opera", "Queen", 1975);
    album_t *album2 = create_album("Led Zeppelin IV", "Led Zeppelin", 1971);
    album_t *album3 = create_album("Hotel California", "Eagles", 1976);
    album_t *album4 = create_album("Imagine", "John Lennon", 1971);
    album_t *album5 = create_album("The Works", "Queen", 1984);

    // Add songs to albums
    add_song_to_album(album1, song1);
    add_song_to_album(album1, song5);
    add_song_to_album(album2, song2);
    add_song_to_album(album3, song3);
    add_song_to_album(album4, song4);

    // Create some artists
    artist_t *artist1 = create_artist("Queen");
    artist_t *artist2 = create_artist("Led Zeppelin");
    artist_t *artist3 = create_artist("Eagles");
    artist_t *artist4 = create_artist("John Lennon");

    // Add albums to artists
    add_album_to_artist(artist1, album1);
    add_album_to_artist(artist1, album5);
    add_album_to_artist(artist2, album2);
    add_album_to_artist(artist3, album3);
    add_album_to_artist(artist4, album4);

    // Print the details of the artists
    print_artist(artist1);
    print_artist(artist2);
    print_artist(artist3);
    print_artist(artist4);

    return 0;
}
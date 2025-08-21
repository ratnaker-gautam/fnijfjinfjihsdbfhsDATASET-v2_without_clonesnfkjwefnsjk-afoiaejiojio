//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: detailed
// music_lib_management_system.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARTISTS 100
#define MAX_SONGS 1000

// Structs for Artists and Songs
typedef struct {
  char name[50];
  char genre[50];
  int num_songs;
} Artist;

typedef struct {
  char title[50];
  char artist[50];
  int duration;
} Song;

// Function prototypes
void add_artist(Artist*, char[], char[]);
void add_song(Song*, char[], char[], int);
void display_artists(Artist*);
void display_songs(Song*);

int main() {
  // Declare and initialize variables
  Artist artists[MAX_ARTISTS];
  Song songs[MAX_SONGS];
  int num_artists = 0;
  int num_songs = 0;

  // Add artists and songs to the library
  add_artist(&artists[num_artists], "John Mayer", "Pop");
  add_artist(&artists[num_artists], "Ed Sheeran", "Pop");
  add_artist(&artists[num_artists], "The Weeknd", "R&B");

  add_song(&songs[num_songs], "Photograph", "John Mayer", 300);
  add_song(&songs[num_songs], "Perfect", "Ed Sheeran", 250);
  add_song(&songs[num_songs], "The Hills", "The Weeknd", 320);

  // Display artists and songs in the library
  display_artists(artists);
  display_songs(songs);

  return 0;
}

// Function definitions
void add_artist(Artist* artist, char* name, char* genre) {
  strcpy(artist->name, name);
  strcpy(artist->genre, genre);
  artist->num_songs = 0;
}

void add_song(Song* song, char* title, char* artist, int duration) {
  strcpy(song->title, title);
  strcpy(song->artist, artist);
  song->duration = duration;
}

void display_artists(Artist* artists) {
  for (int i = 0; i < MAX_ARTISTS; i++) {
    if (artists[i].num_songs > 0) {
      printf("Artist: %s (%s)\n", artists[i].name, artists[i].genre);
    }
  }
}

void display_songs(Song* songs) {
  for (int i = 0; i < MAX_SONGS; i++) {
    if (songs[i].duration > 0) {
      printf("Song: %s by %s (%d seconds)\n", songs[i].title, songs[i].artist, songs[i].duration);
    }
  }
}
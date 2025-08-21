//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of songs and artists
#define MAX_SONGS 100
#define MAX_ARTISTS 100

// Define the data structures for songs and artists
typedef struct {
  char title[50];
  char artist[50];
  int year;
  int duration;
} Song;

typedef struct {
  char name[50];
  char genre[50];
  int num_songs;
  Song songs[MAX_SONGS];
} Artist;

// Define the global variables for the library
Artist artists[MAX_ARTISTS];
int num_artists = 0;

// Function to add a new song to the library
void add_song(char *title, char *artist, int year, int duration) {
  // Check if the artist already exists
  int artist_index = -1;
  for (int i = 0; i < num_artists; i++) {
    if (strcmp(artists[i].name, artist) == 0) {
      artist_index = i;
      break;
    }
  }

  // If the artist does not exist, create a new one
  if (artist_index == -1) {
    strcpy(artists[num_artists].name, artist);
    strcpy(artists[num_artists].genre, "");
    artists[num_artists].num_songs = 0;
    artist_index = num_artists;
    num_artists++;
  }

  // Add the song to the artist's list of songs
  strcpy(artists[artist_index].songs[artists[artist_index].num_songs].title, title);
  strcpy(artists[artist_index].songs[artists[artist_index].num_songs].artist, artist);
  artists[artist_index].songs[artists[artist_index].num_songs].year = year;
  artists[artist_index].songs[artists[artist_index].num_songs].duration = duration;
  artists[artist_index].num_songs++;
}

// Function to print the list of songs in the library
void print_songs() {
  for (int i = 0; i < num_artists; i++) {
    printf("%s\n", artists[i].name);
    for (int j = 0; j < artists[i].num_songs; j++) {
      printf("  %s (%d)\n", artists[i].songs[j].title, artists[i].songs[j].year);
    }
  }
}

// Function to search for a song by title
Song *search_song(char *title) {
  for (int i = 0; i < num_artists; i++) {
    for (int j = 0; j < artists[i].num_songs; j++) {
      if (strcmp(artists[i].songs[j].title, title) == 0) {
        return &artists[i].songs[j];
      }
    }
  }
  return NULL;
}

// Function to main
int main() {
  // Add some songs to the library
  add_song("Bohemian Rhapsody", "Queen", 1975, 360);
  add_song("Stairway to Heaven", "Led Zeppelin", 1971, 480);
  add_song("Hotel California", "Eagles", 1976, 380);
  add_song("Imagine", "John Lennon", 1971, 300);
  add_song("Hey Jude", "The Beatles", 1968, 360);

  // Print the list of songs
  print_songs();

  // Search for a song by title
  Song *song = search_song("Bohemian Rhapsody");
  if (song != NULL) {
    printf("Found song: %s by %s (%d)\n", song->title, song->artist, song->year);
  } else {
    printf("Song not found\n");
  }

  return 0;
}
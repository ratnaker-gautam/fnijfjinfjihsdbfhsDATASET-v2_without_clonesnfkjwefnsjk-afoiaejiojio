//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

typedef struct {
  char title[50];
  char artist[50];
  char album[50];
  int year;
  int track_number;
} song_t;

song_t songs[MAX_SONGS];
int num_songs = 0;

void add_song(song_t song) {
  if (num_songs >= MAX_SONGS) {
    printf("Error: Library is full.\n");
    return;
  }

  songs[num_songs++] = song;
}

void print_library() {
  for (int i = 0; i < num_songs; i++) {
    printf("%s - %s (%s, %d, track %d)\n",
      songs[i].title, songs[i].artist, songs[i].album,
      songs[i].year, songs[i].track_number);
  }
}

void search_library(char *query) {
  for (int i = 0; i < num_songs; i++) {
    if (strstr(songs[i].title, query) ||
        strstr(songs[i].artist, query) ||
        strstr(songs[i].album, query)) {
      printf("%s - %s (%s, %d, track %d)\n",
        songs[i].title, songs[i].artist, songs[i].album,
        songs[i].year, songs[i].track_number);
    }
  }
}

void delete_song(char *title) {
  for (int i = 0; i < num_songs; i++) {
    if (strcmp(songs[i].title, title) == 0) {
      for (int j = i; j < num_songs - 1; j++) {
        songs[j] = songs[j + 1];
      }
      num_songs--;
      return;
    }
  }

  printf("Error: Song not found.\n");
}

int main() {
  // Add some sample songs to the library
  song_t song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1};
  add_song(song1);
  song_t song2 = {"Imagine", "John Lennon", "Imagine", 1971, 1};
  add_song(song2);
  song_t song3 = {"Hotel California", "Eagles", "Hotel California", 1976, 3};
  add_song(song3);

  // Print the library
  printf("Library:\n");
  print_library();

  // Search the library
  printf("\nSearch for \"Queen\":\n");
  search_library("Queen");

  // Delete a song
  printf("\nDelete \"Hotel California\":\n");
  delete_song("Hotel California");

  // Print the library again
  printf("\nLibrary:\n");
  print_library();

  return 0;
}
//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a music library
typedef struct music_library {
  char *name;
  char *artist;
  char *album;
  int year;
  int track_number;
  int duration;
} music_library;

// Define the maximum number of songs in the library
#define MAX_SONGS 100

// Create an array of songs
music_library songs[MAX_SONGS];

// Get the number of songs in the library
int get_num_songs() {
  return sizeof(songs) / sizeof(music_library);
}

// Add a song to the library
void add_song(char *name, char *artist, char *album, int year, int track_number, int duration) {
  // Check if the library is full
  if (get_num_songs() >= MAX_SONGS) {
    printf("Error: The library is full.\n");
    return;
  }

  // Create a new song
  music_library song;
  song.name = strdup(name);
  song.artist = strdup(artist);
  song.album = strdup(album);
  song.year = year;
  song.track_number = track_number;
  song.duration = duration;

  // Add the song to the library
  songs[get_num_songs()] = song;
}

// Print the library
void print_library() {
  for (int i = 0; i < get_num_songs(); i++) {
    printf("%s - %s - %s - %d - %d - %d\n", songs[i].name, songs[i].artist, songs[i].album, songs[i].year, songs[i].track_number, songs[i].duration);
  }
}

// Free the memory allocated for the library
void free_library() {
  for (int i = 0; i < get_num_songs(); i++) {
    free(songs[i].name);
    free(songs[i].artist);
    free(songs[i].album);
  }
}

// Main function
int main() {
  // Add some songs to the library
  add_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1, 5);
  add_song("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 4, 8);
  add_song("Hotel California", "Eagles", "Hotel California", 1976, 3, 7);
  add_song("Imagine", "John Lennon", "Imagine", 1971, 3, 3);
  add_song("I Want to Break Free", "Queen", "The Works", 1984, 2, 4);

  // Print the library
  print_library();

  // Free the memory allocated for the library
  free_library();

  return 0;
}
//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the music library struct
typedef struct MusicLibrary {
  char title[100];
  char artist[100];
  char album[100];
  int year;
  int track;
} MusicLibrary;

// Declare the music library array
MusicLibrary musicLibrary[100];

// Initialize the music library array
void initMusicLibrary() {
  for (int i = 0; i < 100; i++) {
    strcpy(musicLibrary[i].title, "");
    strcpy(musicLibrary[i].artist, "");
    strcpy(musicLibrary[i].album, "");
    musicLibrary[i].year = 0;
    musicLibrary[i].track = 0;
  }
}

// Add a song to the music library
void addSong(char *title, char *artist, char *album, int year, int track) {
  for (int i = 0; i < 100; i++) {
    if (strcmp(musicLibrary[i].title, "") == 0) {
      strcpy(musicLibrary[i].title, title);
      strcpy(musicLibrary[i].artist, artist);
      strcpy(musicLibrary[i].album, album);
      musicLibrary[i].year = year;
      musicLibrary[i].track = track;
      break;
    }
  }
}

// Print the music library
void printMusicLibrary() {
  for (int i = 0; i < 100; i++) {
    if (strcmp(musicLibrary[i].title, "") != 0) {
      printf("%s - %s - %s - %d - %d\n", musicLibrary[i].title, musicLibrary[i].artist, musicLibrary[i].album, musicLibrary[i].year, musicLibrary[i].track);
    }
  }
}

// Main function
int main() {
  // Initialize the music library
  initMusicLibrary();

  // Add some songs to the music library
  addSong("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1);
  addSong("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 1);
  addSong("Hotel California", "Eagles", "Hotel California", 1976, 1);
  addSong("Thriller", "Michael Jackson", "Thriller", 1982, 1);
  addSong("Imagine", "John Lennon", "Imagine", 1971, 1);

  // Print the music library
  printMusicLibrary();

  return 0;
}
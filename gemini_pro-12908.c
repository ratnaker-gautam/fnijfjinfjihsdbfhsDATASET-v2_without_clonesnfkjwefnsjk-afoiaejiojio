//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Music Library Database
typedef struct music_library {
  char name[50];
  int num_songs;
  char songs[100][50];
} music_library;

// Main Function
int main() {
  // Create a music library
  music_library library = {"My Awesome Library", 0, {""}};

  // Add some mind-blowing songs
  library.num_songs = 5;
  strcpy(library.songs[0], "Thunderstruck");
  strcpy(library.songs[1], "Smoke on the Water");
  strcpy(library.songs[2], "Stairway to Heaven");
  strcpy(library.songs[3], "Bohemian Rhapsody");
  strcpy(library.songs[4], "Sweet Child O' Mine");

  // Electrify the console with the library's details
  printf("Introducing %s, a library that'll make your ears beg for mercy!\n", library.name);
  printf("Songs in the spotlight: %d\n", library.num_songs);

  // Get ready for an electrifying search
  printf("\nWhat song are you craving, O wise listener?\n");
  char search_song[50];
  scanf("%s", search_song);

  // Search the library like a boss
  int found = 0;
  for (int i = 0; i < library.num_songs; i++) {
    if (strcmp(library.songs[i], search_song) == 0) {
      found = 1;
      break;
    }
  }

  // Deliver the electric verdict
  if (found) {
    printf("Boom! '%s' is in your library. Prepare for an eargasm!\n", search_song);
  } else {
    printf("Oh no, that melody is still elusive. Keep searching!\n");
  }

  // Wave goodbye with a final shock
  printf("\nThank you for rocking with the C Music Library Manager! Your musical journey awaits.\n");

  return 0;
}
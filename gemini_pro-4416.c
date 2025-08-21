//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

struct Song {
  char title[50];
  char artist[50];
  int year;
};

struct Library {
  struct Song songs[MAX_SONGS];
  int num_songs;
};

void add_song(struct Library *library, struct Song *song) {
  if (library->num_songs < MAX_SONGS) {
    library->songs[library->num_songs++] = *song;
  } else {
    printf("Library is full!\n");
  }
}

void print_library(struct Library *library) {
  for (int i = 0; i < library->num_songs; i++) {
    printf("%s by %s (%d)\n", library->songs[i].title, library->songs[i].artist, library->songs[i].year);
  }
}

void search_library(struct Library *library, char *query) {
  for (int i = 0; i < library->num_songs; i++) {
    if (strstr(library->songs[i].title, query) != NULL || strstr(library->songs[i].artist, query) != NULL) {
      printf("%s by %s (%d)\n", library->songs[i].title, library->songs[i].artist, library->songs[i].year);
    }
  }
}

void delete_song(struct Library *library, char *title) {
  for (int i = 0; i < library->num_songs; i++) {
    if (strcmp(library->songs[i].title, title) == 0) {
      for (int j = i; j < library->num_songs - 1; j++) {
        library->songs[j] = library->songs[j + 1];
      }
      library->num_songs--;
      break;
    }
  }
}

int main() {
  struct Library library;
  library.num_songs = 0;

  struct Song song1 = {"Bohemian Rhapsody", "Queen", 1975};
  struct Song song2 = {"Stairway to Heaven", "Led Zeppelin", 1971};
  struct Song song3 = {"Hotel California", "Eagles", 1976};

  add_song(&library, &song1);
  add_song(&library, &song2);
  add_song(&library, &song3);

  print_library(&library);

  printf("\nSearching for \"queen\":\n");
  search_library(&library, "queen");

  printf("\nDeleting \"Stairway to Heaven\":\n");
  delete_song(&library, "Stairway to Heaven");

  print_library(&library);

  return 0;
}
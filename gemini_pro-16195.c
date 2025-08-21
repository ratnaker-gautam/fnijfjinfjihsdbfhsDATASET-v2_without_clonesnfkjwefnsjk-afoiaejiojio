//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct song {
  char *title;
  char *artist;
  int year;
  int length;
};

struct node {
  struct song *song;
  struct node *next;
};

struct music_library {
  struct node *head;
  int size;
};

struct music_library *create_music_library() {
  struct music_library *library = malloc(sizeof(struct music_library));
  library->head = NULL;
  library->size = 0;
  return library;
}

void add_song_to_library(struct music_library *library, struct song *song) {
  struct node *new_node = malloc(sizeof(struct node));
  new_node->song = song;
  new_node->next = library->head;
  library->head = new_node;
  library->size++;
}

void remove_song_from_library(struct music_library *library, struct song *song) {
  struct node *current_node = library->head;
  struct node *previous_node = NULL;

  while (current_node != NULL) {
    if (strcmp(current_node->song->title, song->title) == 0 &&
        strcmp(current_node->song->artist, song->artist) == 0 &&
        current_node->song->year == song->year &&
        current_node->song->length == song->length) {
      if (previous_node == NULL) {
        library->head = current_node->next;
      } else {
        previous_node->next = current_node->next;
      }
      free(current_node->song);
      free(current_node);
      library->size--;
      break;
    }

    previous_node = current_node;
    current_node = current_node->next;
  }
}

void print_music_library(struct music_library *library) {
  struct node *current_node = library->head;

  while (current_node != NULL) {
    printf("%s - %s (%d) [%d:%02d]\n", current_node->song->title,
           current_node->song->artist, current_node->song->year,
           current_node->song->length / 60, current_node->song->length % 60);
    current_node = current_node->next;
  }
}

void free_music_library(struct music_library *library) {
  struct node *current_node = library->head;

  while (current_node != NULL) {
    struct node *next_node = current_node->next;
    free(current_node->song);
    free(current_node);
    current_node = next_node;
  }

  free(library);
}

int main() {
  struct music_library *library = create_music_library();

  struct song *song1 = malloc(sizeof(struct song));
  song1->title = "Bohemian Rhapsody";
  song1->artist = "Queen";
  song1->year = 1975;
  song1->length = 360;

  struct song *song2 = malloc(sizeof(struct song));
  song2->title = "Stairway to Heaven";
  song2->artist = "Led Zeppelin";
  song2->year = 1971;
  song2->length = 480;

  struct song *song3 = malloc(sizeof(struct song));
  song3->title = "Hotel California";
  song3->artist = "Eagles";
  song3->year = 1976;
  song3->length = 390;

  add_song_to_library(library, song1);
  add_song_to_library(library, song2);
  add_song_to_library(library, song3);

  print_music_library(library);

  remove_song_from_library(library, song2);

  printf("\n");
  print_music_library(library);

  free_music_library(library);

  return 0;
}
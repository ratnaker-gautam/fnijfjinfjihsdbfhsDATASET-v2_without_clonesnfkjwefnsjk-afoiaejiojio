//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct song {
  char *title;
  char *artist;
  char *album;
  int year;
  int track_number;
} song;

typedef struct node {
  song *data;
  struct node *next;
} node;

typedef struct library {
  node *head;
  node *tail;
  int size;
} library;

library *create_library() {
  library *new_library = (library *)malloc(sizeof(library));
  new_library->head = NULL;
  new_library->tail = NULL;
  new_library->size = 0;
  return new_library;
}

void add_song_to_library(library *lib, song *new_song) {
  node *new_node = (node *)malloc(sizeof(node));
  new_node->data = new_song;
  new_node->next = NULL;

  if (lib->head == NULL) {
    lib->head = new_node;
    lib->tail = new_node;
  } else {
    lib->tail->next = new_node;
    lib->tail = new_node;
  }

  lib->size++;
}

void print_library(library *lib) {
  node *current = lib->head;

  while (current != NULL) {
    printf("%s by %s from the album %s (%d)\n", current->data->title, current->data->artist, current->data->album, current->data->year);
    current = current->next;
  }
}

int main() {
  library *my_library = create_library();

  song *song1 = (song *)malloc(sizeof(song));
  song1->title = "Bohemian Rhapsody";
  song1->artist = "Queen";
  song1->album = "A Night at the Opera";
  song1->year = 1975;
  song1->track_number = 1;

  song *song2 = (song *)malloc(sizeof(song));
  song2->title = "Stairway to Heaven";
  song2->artist = "Led Zeppelin";
  song2->album = "Led Zeppelin IV";
  song2->year = 1971;
  song2->track_number = 4;

  song *song3 = (song *)malloc(sizeof(song));
  song3->title = "Imagine";
  song3->artist = "John Lennon";
  song3->album = "Imagine";
  song3->year = 1971;
  song3->track_number = 1;

  add_song_to_library(my_library, song1);
  add_song_to_library(my_library, song2);
  add_song_to_library(my_library, song3);

  print_library(my_library);

  return 0;
}
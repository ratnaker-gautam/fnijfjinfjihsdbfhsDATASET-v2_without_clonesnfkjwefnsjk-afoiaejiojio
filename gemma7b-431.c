//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GHOST_COUNT 5
#define HOUSE_SIZE 10

typedef struct Ghost {
  char name[20];
  int room;
  int is_active;
} Ghost;

Ghost ghosts[GHOST_COUNT] = {
  {"Annabelle", 3, 1},
  {"The Babbling Lady", 5, 1},
  {"The Crimson Countess", 2, 1},
  {"The Dancing Devil", 4, 1},
  {"The Phantom of the Hallway", 6, 1}
};

void initialize_house(int size) {
  int i;
  for (i = 0; i < size; i++) {
    printf("Room %d: ", i + 1);
  }
  printf("\n");
}

void spawn_ghosts(int count) {
  int i;
  for (i = 0; i < count; i++) {
    ghosts[i].is_active = 1;
  }
}

void haunt_house(int size) {
  int i;
  for (i = 0; i < size; i++) {
    printf("Ghostly presence detected in room %d!\n", i + 1);
  }
}

int main() {
  initialize_house(HOUSE_SIZE);
  spawn_ghosts(GHOST_COUNT);
  haunt_house(HOUSE_SIZE);

  return 0;
}
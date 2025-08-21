//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room;
  int active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room = -1;
    ghosts[i].active = 0;
  }
}

void spawnGhost() {
  Ghost newGhost;
  newGhost.name[0] = 'A' + rand() % MAX_GHOSTS;
  newGhost.room = rand() % 5;
  newGhost.active = 1;

  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (!ghosts[i].active) {
      ghosts[i] = newGhost;
      break;
    }
  }
}

void hauntHouse() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].active) {
      printf("Ghost %s is haunting room %d!\n", ghosts[i].name, ghosts[i].room);
    }
  }
}

int main() {
  initializeGhosts();

  for (int i = 0; i < 10; i++) {
    spawnGhost();
  }

  hauntHouse();

  return 0;
}
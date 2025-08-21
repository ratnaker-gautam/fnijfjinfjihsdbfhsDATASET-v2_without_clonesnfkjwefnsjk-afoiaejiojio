//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost {
  char name[20];
  int room;
  int type;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room = -1;
    ghosts[i].type = -1;
  }
}

void spawnGhost() {
  Ghost newGhost;
  newGhost.name[0] = 'A' + rand() % MAX_GHOULS;
  newGhost.room = rand() % 5;
  newGhost.type = rand() % 3;

  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].name[0] == '\0') {
      ghosts[i] = newGhost;
      break;
    }
  }
}

void haunt() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].name[0] != '\0') {
      switch (ghosts[i].type) {
        case 0:
          printf("The door creaks open...\n");
          break;
        case 1:
          printf("A cold wind blows...\n");
          break;
        case 2:
          printf("The hairs on your neck stand on end...\n");
          break;
      }
    }
  }
}

int main() {
  initializeGhosts();
  spawnGhost();
  haunt();

  return 0;
}
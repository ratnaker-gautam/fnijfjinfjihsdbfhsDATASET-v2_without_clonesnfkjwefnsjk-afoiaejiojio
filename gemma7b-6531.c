//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
  char name[20];
  int room;
  int health;
  int action;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room = -1;
    ghosts[i].health = 100;
    ghosts[i].action = 0;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    switch (ghosts[i].action) {
      case 0:
        ghosts[i].room = rand() % 5;
        break;
      case 1:
        ghosts[i].health--;
        break;
      case 2:
        ghosts[i].name[0] = 'A';
        break;
    }
  }
}

void interactWithGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].name[0] != '\0') {
      printf("You encounter a ghost named %s in room %d.\n", ghosts[i].name, ghosts[i].room);
      switch (ghosts[i].action) {
        case 0:
          printf("The ghost moves to a new room.\n");
          break;
        case 1:
          printf("The ghost attacks you, but you survive.\n");
          break;
        case 2:
          printf("The ghost tries to scare you, but you are unaffected.\n");
          break;
      }
    }
  }
}

int main() {
  initializeGhosts();
  moveGhosts();
  interactWithGhosts();

  return 0;
}
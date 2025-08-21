//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
  char name[20];
  int room;
  int type;
  int active;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].active = 0;
  }
}

void activateGhost(int index) {
  ghosts[index].active = 1;
}

int getGhostRoom(int index) {
  return ghosts[index].room;
}

void setGhostRoom(int index, int room) {
  ghosts[index].room = room;
}

int main() {
  initializeGhosts();

  srand(time(NULL));

  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = 'A' + i;
    ghosts[i].room = rand() % 5;
    ghosts[i].type = rand() % 3;
  }

  for (int i = 0; i < MAX_GHOULS; i++) {
    activateGhost(i);
  }

  for (int i = 0; i < MAX_GHOULS; i++) {
    printf("Ghost %c is in room %d, type %d, active %d\n", ghosts[i].name[0], getGhostRoom(i), ghosts[i].type, ghosts[i].active);
  }

  return 0;
}
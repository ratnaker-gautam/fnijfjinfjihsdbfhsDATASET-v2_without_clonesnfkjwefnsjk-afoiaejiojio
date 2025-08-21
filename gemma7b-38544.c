//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
  char name[20];
  int health;
  int location[2];
  int direction;
  int speed;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].health = 100;
    ghosts[i].location[0] = rand() % 10;
    ghosts[i].location[1] = rand() % 10;
    ghosts[i].direction = rand() % 4;
    ghosts[i].speed = rand() % 3 + 1;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    switch (ghosts[i].direction) {
      case 0:
        ghosts[i].location[0]++;
        break;
      case 1:
        ghosts[i].location[0]--;
        break;
      case 2:
        ghosts[i].location[1]++;
        break;
      case 3:
        ghosts[i].location[1]--;
        break;
    }

    ghosts[i].location[0] = (ghosts[i].location[0] >= 10) ? 0 : ghosts[i].location[0];
    ghosts[i].location[1] = (ghosts[i].location[1] >= 10) ? 0 : ghosts[i].location[1];
  }
}

void interactGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    printf("Ghost %s is at (%d, %d) with health %d\n", ghosts[i].name, ghosts[i].location[0], ghosts[i].location[1], ghosts[i].health);
  }
}

int main() {
  initializeGhosts();
  moveGhosts();
  interactGhosts();

  return 0;
}
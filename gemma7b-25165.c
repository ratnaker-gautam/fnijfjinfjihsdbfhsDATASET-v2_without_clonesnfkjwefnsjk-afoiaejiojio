//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5
#define GHOUL_SPEED 2

typedef struct Ghost {
  char name[20];
  int x, y, z;
  int speed;
  int direction;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].x = rand() % 10;
    ghosts[i].y = rand() % 10;
    ghosts[i].z = rand() % 10;
    ghosts[i].speed = GHOUL_SPEED;
    ghosts[i].direction = rand() % 4;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    switch (ghosts[i].direction) {
      case 0:
        ghosts[i].x++;
        break;
      case 1:
        ghosts[i].x--;
        break;
      case 2:
        ghosts[i].y++;
        break;
      case 3:
        ghosts[i].y--;
        break;
    }

    ghosts[i].z++;
  }
}

void displayGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    printf("Ghost %d: (%d, %d, %d)\n", i + 1, ghosts[i].x, ghosts[i].y, ghosts[i].z);
  }
}

int main() {
  initializeGhosts();
  moveGhosts();
  displayGhosts();

  return 0;
}
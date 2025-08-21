//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5
#define GHOUL_SPEED 2

struct Ghost {
  char name[20];
  int x, y;
  int direction;
  int speed;
};

void initializeGhosts(struct Ghost ghosts[], int numGhosts) {
  for (int i = 0; i < numGhosts; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].x = rand() % 10;
    ghosts[i].y = rand() % 10;
    ghosts[i].direction = rand() % 4;
    ghosts[i].speed = GHOUL_SPEED;
  }
}

void moveGhosts(struct Ghost ghosts[], int numGhosts) {
  for (int i = 0; i < numGhosts; i++) {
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
    ghosts[i].x = (ghosts[i].x < 0) ? 0 : ghosts[i].x;
    ghosts[i].x = (ghosts[i].x >= 10) ? 10 : ghosts[i].x;
    ghosts[i].y = (ghosts[i].y < 0) ? 0 : ghosts[i].y;
    ghosts[i].y = (ghosts[i].y >= 10) ? 10 : ghosts[i].y;
  }
}

int main() {
  struct Ghost ghosts[MAX_GHOULS];
  initializeGhosts(ghosts, MAX_GHOULS);

  for (int i = 0; i < MAX_GHOULS; i++) {
    printf("Ghost %d: name: %s, x: %d, y: %d, direction: %d, speed: %d\n", i, ghosts[i].name, ghosts[i].x, ghosts[i].y, ghosts[i].direction, ghosts[i].speed);
  }

  moveGhosts(ghosts, MAX_GHOULS);

  for (int i = 0; i < MAX_GHOULS; i++) {
    printf("Ghost %d: name: %s, x: %d, y: %d, direction: %d, speed: %d\n", i, ghosts[i].name, ghosts[i].x, ghosts[i].y, ghosts[i].direction, ghosts[i].speed);
  }

  return 0;
}
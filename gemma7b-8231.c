//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10
#define GHOUL_SPEED 5

typedef struct Ghost {
  char name[20];
  int x, y;
  int direction;
  time_t timestamp;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].x = -1;
    ghosts[i].y = -1;
    ghosts[i].direction = -1;
    ghosts[i].timestamp = 0;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    switch (ghosts[i].direction) {
      case 0:
        ghosts[i].x++;
        break;
      case 1:
        ghosts[i].y++;
        break;
      case 2:
        ghosts[i].x--;
        break;
      case 3:
        ghosts[i].y--;
        break;
    }

    ghosts[i].timestamp = time(NULL);
  }
}

void drawGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    printf("%c ", ghosts[i].name[0]);
  }
  printf("\n");
}

int main() {
  initializeGhosts();

  for (int i = 0; i < 10; i++) {
    moveGhosts();
    drawGhosts();
  }

  return 0;
}
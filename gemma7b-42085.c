//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_GHOULS 10

typedef struct Ghost {
  char name[20];
  int room_num;
  int health;
  int speed;
  int direction;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room_num = -1;
    ghosts[i].health = 100;
    ghosts[i].speed = 0;
    ghosts[i].direction = 0;
  }
}

void spawnGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = 'A' + i;
    ghosts[i].room_num = rand() % 5;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    switch (ghosts[i].direction) {
      case 0:
        ghosts[i].speed = rand() % 5;
        ghosts[i].direction = rand() % 4;
        break;
      case 1:
        ghosts[i].speed = -rand() % 5;
        ghosts[i].direction = rand() % 4;
        break;
      case 2:
        ghosts[i].speed = rand() % 5;
        ghosts[i].direction = rand() % 4;
        break;
      case 3:
        ghosts[i].speed = -rand() % 5;
        ghosts[i].direction = rand() % 4;
        break;
    }
  }
}

void attackGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].health -= rand() % 10;
  }
}

void checkGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].health <= 0) {
      ghosts[i].name[0] = '\0';
      ghosts[i].room_num = -1;
    }
  }
}

int main() {
  initializeGhosts();
  spawnGhosts();
  moveGhosts();
  attackGhosts();
  checkGhosts();

  return 0;
}
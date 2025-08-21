//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
  char name[20];
  int room;
  int health;
  int speed;
  int direction;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
  {"Mr. Jones", 1, 100, 2, 1},
  {"Mrs. Smith", 2, 80, 1, 0},
  {"Mr. Brown", 3, 60, 3, 2},
  {"Ms. Johnson", 4, 40, 2, 1},
  {"Mr. Green", 5, 20, 1, 0}
};

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    switch (ghosts[i].direction) {
      case 0:
        ghosts[i].room++;
        break;
      case 1:
        ghosts[i].room--;
        break;
      case 2:
        ghosts[i].room += 2;
        break;
      case 3:
        ghosts[i].room -= 2;
        break;
    }

    if (ghosts[i].health <= 0) {
      ghosts[i].direction = -1;
    }
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].direction = rand() % 4;
  }

  moveGhosts();

  for (int i = 0; i < MAX_GHOULS; i++) {
    printf("Ghost %s is in room %d.\n", ghosts[i].name, ghosts[i].room);
  }

  return 0;
}
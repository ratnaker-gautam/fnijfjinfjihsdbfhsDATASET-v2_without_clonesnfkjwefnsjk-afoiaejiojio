//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
  char name[20];
  int strength;
  int location;
  int target;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].strength = 0;
    ghosts[i].location = -1;
    ghosts[i].target = -1;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].location != ghosts[i].target) {
      int direction = rand() % 4;
      switch (direction) {
        case 0:
          ghosts[i].location--;
          break;
        case 1:
          ghosts[i].location++;
          break;
        case 2:
          ghosts[i].location--;
          break;
        case 3:
          ghosts[i].location++;
          break;
      }
    }
  }
}

int main() {
  initializeGhosts();

  while (1) {
    moveGhosts();

    for (int i = 0; i < MAX_GHOULS; i++) {
      printf("%s is at location %d.\n", ghosts[i].name, ghosts[i].location);
    }

    sleep(1);
  }

  return 0;
}
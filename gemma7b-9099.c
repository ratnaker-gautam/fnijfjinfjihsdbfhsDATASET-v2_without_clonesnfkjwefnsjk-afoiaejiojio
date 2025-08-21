//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
  char name[20];
  int strength;
  int location;
  int target_location;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].strength = 0;
    ghosts[i].location = 0;
    ghosts[i].target_location = 0;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    int direction = rand() % 4;
    switch (direction) {
      case 0:
        ghosts[i].location++;
        break;
      case 1:
        ghosts[i].location--;
        break;
      case 2:
        ghosts[i].location += 2;
        break;
      case 3:
        ghosts[i].location -= 2;
        break;
    }

    if (ghosts[i].location > 10) {
      ghosts[i].location = 0;
    } else if (ghosts[i].location < 0) {
      ghosts[i].location = 10;
    }

    ghosts[i].target_location = rand() % 10;
  }
}

void interactWithGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].location == ghosts[i].target_location) {
      printf("Ghost %s is at your location!\n", ghosts[i].name);
      printf("Prepare for a scare...\n");
      sleep(2);
    }
  }
}

int main() {
  initializeGhosts();
  moveGhosts();
  interactWithGhosts();

  return 0;
}
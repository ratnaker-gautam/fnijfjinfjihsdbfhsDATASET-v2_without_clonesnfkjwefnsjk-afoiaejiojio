//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5
#define GHOUL_SPEED 2
#define ROOM_NUMS 3

typedef struct Ghost {
  char name[20];
  int roomNum;
  int targetRoom;
  int speed;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].roomNum = -1;
    ghosts[i].targetRoom = -1;
    ghosts[i].speed = GHOUL_SPEED;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].roomNum != ghosts[i].targetRoom) {
      int direction = ghosts[i].targetRoom - ghosts[i].roomNum;
      switch (direction) {
        case 1:
          ghosts[i].roomNum++;
          break;
        case -1:
          ghosts[i].roomNum--;
          break;
        case 0:
          ghosts[i].roomNum = ghosts[i].targetRoom;
          break;
      }
    }
  }
}

int main() {
  initializeGhosts();

  // Simulate a haunted house
  for (int i = 0; i < 10; i++) {
    moveGhosts();
    // Add other haunted house events here
  }

  return 0;
}
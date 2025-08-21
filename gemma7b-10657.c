//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_GHOSTS 10
#define GHOST_MOVEMENT_SPEED 2

typedef struct Ghost {
  char name[20];
  int room_num;
  int current_location;
  int target_location;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room_num = 0;
    ghosts[i].current_location = 0;
    ghosts[i].target_location = 0;
  }
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    int dx = ghosts[i].target_location - ghosts[i].current_location;
    int dy = ghosts[i].target_location - ghosts[i].current_location;
    int distance = sqrt(dx * dx + dy * dy);

    if (distance < GHOST_MOVEMENT_SPEED) {
      ghosts[i].current_location = ghosts[i].target_location;
    } else {
      ghosts[i].current_location += dx / distance * GHOST_MOVEMENT_SPEED;
      ghosts[i].current_location += dy / distance * GHOST_MOVEMENT_SPEED;
    }
  }
}

void displayGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    printf("Ghost: %s, Room: %d, Location: (%d, %d)\n", ghosts[i].name, ghosts[i].room_num, ghosts[i].current_location, ghosts[i].target_location);
  }
}

int main() {
  initializeGhosts();

  // Simulate ghostly activity
  moveGhosts();
  displayGhosts();

  return 0;
}
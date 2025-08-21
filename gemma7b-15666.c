//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
  char name[20];
  int room;
  int health;
  int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room = -1;
    ghosts[i].health = 100;
    ghosts[i].is_active = 0;
  }
}

void activateGhost(int room) {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].room == room && ghosts[i].is_active == 0) {
      ghosts[i].is_active = 1;
    }
  }
}

void moveGhost(int room) {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].is_active && ghosts[i].room != room) {
      ghosts[i].room = room;
    }
  }
}

void checkGhostHealth() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].health <= 0) {
      ghosts[i].is_active = 0;
    }
  }
}

int main() {
  initializeGhosts();

  // Activate ghosts in different rooms
  activateGhost(1);
  activateGhost(3);

  // Move ghosts to different rooms
  moveGhost(2);
  moveGhost(4);

  // Check ghost health
  checkGhostHealth();

  // Print ghost locations
  for (int i = 0; i < MAX_GHOSTS; i++) {
    printf("Ghost: %s, Room: %d, Health: %d\n", ghosts[i].name, ghosts[i].room, ghosts[i].health);
  }

  return 0;
}
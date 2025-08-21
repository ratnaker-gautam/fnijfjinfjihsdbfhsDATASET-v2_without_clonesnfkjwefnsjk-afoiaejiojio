//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

struct Ghost {
  char name[20];
  int room;
  int personality;
  int action;
  int health;
};

void haunt(struct Ghost *ghost) {
  switch (ghost->action) {
    case 0:
      printf("%s is whispering secrets...\n", ghost->name);
      break;
    case 1:
      printf("%s is moving slowly...\n", ghost->name);
      break;
    case 2:
      printf("%s is yelling...\n", ghost->name);
      break;
    case 3:
      printf("%s is attacking...\n", ghost->name);
      break;
  }
}

int main() {
  struct Ghost ghosts[MAX_GHOSTS];
  int i;

  // Create ghosts
  for (i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room = -1;
    ghosts[i].personality = -1;
    ghosts[i].action = -1;
    ghosts[i].health = -1;
  }

  // Randomly assign ghosts to rooms
  for (i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].room = rand() % 5;
  }

  // Randomly assign personalities to ghosts
  for (i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].personality = rand() % 3;
  }

  // Randomly assign actions to ghosts
  for (i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].action = rand() % 4;
  }

  // Haunt the house
  for (i = 0; i < MAX_GHOSTS; i++) {
    haunt(&ghosts[i]);
  }

  return 0;
}
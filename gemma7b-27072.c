//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
  char name[20];
  int room;
  int state;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Sarah", 1, 0},
  {"John", 2, 1},
  {"Mary", 3, 2},
  {"Tom", 4, 3},
  {"Alice", 5, 4},
  {"Bob", 6, 5},
  {"Alice", 7, 6},
  {"Tom", 8, 7},
  {"Mary", 9, 8},
  {"John", 10, 9}
};

void moveGhost(Ghost *ghost) {
  switch (ghost->state) {
    case 0:
      ghost->room++;
      break;
    case 1:
      ghost->room--;
      break;
    case 2:
      ghost->room += 2;
      break;
  }

  ghost->state = (ghost->state + 1) % 3;
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAX_GHOSTS; i++) {
    moveGhost(&ghosts[i]);
  }

  for (int i = 0; i < MAX_GHOSTS; i++) {
    printf("%s is in room %d.\n", ghosts[i].name, ghosts[i].room);
  }

  return 0;
}
//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
  char name[20];
  int room;
  int action;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
  {"Alice", 1, 1},
  {"Bob", 2, 2},
  {"Charlie", 3, 3},
  {"Dave", 4, 4},
  {"Emily", 5, 5}
};

void move_ghosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    switch (ghosts[i].action) {
      case 1:
        ghosts[i].room++;
        break;
      case 2:
        ghosts[i].room--;
        break;
      case 3:
        ghosts[i].room += 2;
        break;
      case 4:
        ghosts[i].room -= 2;
        break;
    }
  }
}

void interact_with_ghosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    printf("Ghost: %s, Room: %d\n", ghosts[i].name, ghosts[i].room);
  }
}

int main() {
  srand(time(NULL));

  move_ghosts();
  interact_with_ghosts();

  return 0;
}
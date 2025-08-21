//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room_num;
  int personality;
  int actions_taken;
} Ghost;

Ghost ghosts[NUM_GHOSTS] = {
  {"Sally", 1, 0, 0},
  {"Bob", 2, 1, 0},
  {"Mary", 3, 2, 0},
  {"John", 4, 3, 0},
  {"Alice", 5, 4, 0}
};

void move_ghost(Ghost *ghost) {
  int direction = rand() % 4;
  switch (direction) {
    case 0:
      ghost->room_num++;
      break;
    case 1:
      ghost->room_num--;
      break;
    case 2:
      ghost->room_num += 2;
      break;
    case 3:
      ghost->room_num -= 2;
      break;
  }
}

void interact_with_ghost(Ghost *ghost) {
  switch (ghost->personality) {
    case 0:
      printf("Ghost: %s whispers secrets.\n", ghost->name);
      break;
    case 1:
      printf("Ghost: %s tries to scare you.\n", ghost->name);
      break;
    case 2:
      printf("Ghost: %s wants to play a game.\n", ghost->name);
      break;
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < NUM_GHOSTS; i++) {
    move_ghost(&ghosts[i]);
    interact_with_ghost(&ghosts[i]);
  }

  return 0;
}
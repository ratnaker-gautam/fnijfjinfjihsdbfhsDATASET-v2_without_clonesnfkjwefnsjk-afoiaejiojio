//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room_num;
  int action_num;
  int is_active;
} Ghost;

Ghost ghosts[NUM_GHOSTS] = {
  {"Sally", 1, 1, 1},
  {"Jack", 2, 2, 1},
  {"Mary", 3, 3, 1},
  {"Bob", 4, 4, 1},
  {"Alice", 5, 5, 1}
};

void move_ghost(Ghost *ghost) {
  switch (ghost->action_num) {
    case 1:
      ghost->room_num = (ghost->room_num + 1) % NUM_GHOSTS;
      break;
    case 2:
      ghost->room_num = (ghost->room_num - 1) % NUM_GHOSTS;
      break;
    case 3:
      ghost->room_num = (ghost->room_num * 2) % NUM_GHOSTS;
      break;
  }
}

void interact_with_ghost(Ghost *ghost) {
  switch (ghost->action_num) {
    case 1:
      printf("Ghost %s is moving to room %d.\n", ghost->name, ghost->room_num);
      break;
    case 2:
      printf("Ghost %s is moving to room %d.\n", ghost->name, ghost->room_num);
      break;
    case 3:
      printf("Ghost %s is multiplying to room %d.\n", ghost->name, ghost->room_num);
      break;
  }
}

int main() {
  int i;
  srand(time(NULL));

  for (i = 0; i < NUM_GHOSTS; i++) {
    move_ghost(&ghosts[i]);
    interact_with_ghost(&ghosts[i]);
  }

  return 0;
}
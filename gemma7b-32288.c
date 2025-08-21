//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOM_COUNT 5
#define GHOST_COUNT 3

typedef struct Ghost {
  char name[20];
  int room_num;
  int movement_speed;
  int sound_effect;
} Ghost;

Ghost ghosts[GHOST_COUNT] = {
  {"Mr. Jones", 2, 2, 1},
  {"Ms. Smith", 3, 3, 2},
  {"Mr. Brown", 4, 1, 3}
};

void enter_room(int room_num) {
  printf("You have entered room %d!\n", room_num);
  switch (room_num) {
    case 1:
      printf("The room is dark and empty.\n");
      break;
    case 2:
      printf("The room is filled with books and papers. You hear a rustling sound.\n");
      break;
    case 3:
      printf("The room is a library. You hear the sound of a book closing.\n");
      break;
    case 4:
      printf("The room is a kitchen. You hear the sound of a frying pan sizzling.\n");
      break;
    case 5:
      printf("The room is a living room. You hear the sound of a ticking clock.\n");
      break;
  }
}

void move_ghost(Ghost *ghost) {
  int new_room_num = rand() % ROOM_COUNT + 1;
  if (new_room_num != ghost->room_num) {
    ghost->room_num = new_room_num;
  }
}

void make_sound(int sound_effect) {
  switch (sound_effect) {
    case 1:
      printf("You hear a scream.\n");
      break;
    case 2:
      printf("You hear a moan.\n");
      break;
    case 3:
      printf("You hear a banging sound.\n");
      break;
  }
}

int main() {
  srand(time(NULL));
  int room_num = rand() % ROOM_COUNT + 1;
  enter_room(room_num);

  for (int i = 0; i < GHOST_COUNT; i++) {
    move_ghost(&ghosts[i]);
    make_sound(ghosts[i].sound_effect);
  }

  return 0;
}
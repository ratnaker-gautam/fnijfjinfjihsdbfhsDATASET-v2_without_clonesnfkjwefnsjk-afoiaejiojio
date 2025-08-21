//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room_num;
  int active;
  float haunt_rating;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Mr. Bartholomew", 1, 1, 8.5},
  {"Miss Amelia", 2, 1, 7.2},
  {"The Disembodied", 3, 0, 9.0},
  {"The Phantom Bride", 4, 1, 6.8},
  {"The Blood Countess", 5, 0, 8.2}
};

void haunt_sound(int room_num) {
  switch (room_num) {
    case 1:
      printf("Screech and moan...\n");
      break;
    case 2:
      printf("Whispering voices...\n");
      break;
    case 3:
      printf("Moaning and groaning...\n");
      break;
    case 4:
      printf("Screaming and weeping...\n");
      break;
    case 5:
      printf("The sound of dripping blood...\n");
      break;
  }
}

void haunt_presence(Ghost *ghost) {
  if (ghost->active) {
    printf("%s's presence is felt...\n", ghost->name);
  } else {
    printf("%s is slumbering...\n", ghost->name);
  }
}

int main() {
  srand(time(NULL));
  int room_num = rand() % MAX_GHOSTS;
  Ghost *ghost = &ghosts[room_num];

  haunt_sound(ghost->room_num);
  haunt_presence(ghost);

  return 0;
}
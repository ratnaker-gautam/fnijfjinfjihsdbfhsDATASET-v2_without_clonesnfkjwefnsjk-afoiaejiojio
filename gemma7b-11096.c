//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int haunt_location;
  int fear_level;
  int actions_taken;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Mary", 1, 3, 0},
  {"John", 2, 2, 0},
  {"Sarah", 3, 4, 0},
  {"William", 4, 3, 0},
  {"Alice", 5, 2, 0}
};

void initialize_haunted_house(void) {
  srand(time(NULL));
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].actions_taken = rand() % 3;
  }
}

void haunt_house(void) {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    switch (ghosts[i].actions_taken) {
      case 0:
        printf("%s is whispering secrets...\n", ghosts[i].name);
        break;
      case 1:
        printf("%s is moving furniture...\n", ghosts[i].name);
        break;
      case 2:
        printf("%s is trying to scare you...\n", ghosts[i].name);
        break;
    }
  }
}

int main(void) {
  initialize_haunted_house();
  haunt_house();

  return 0;
}
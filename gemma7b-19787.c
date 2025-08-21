//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room_num;
  int is_active;
  int movement_speed;
  int sound_effect;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Mr. Jones", 1, 1, 2, 1},
  {"Mrs. Smith", 2, 0, 1, 2},
  {"The Phantom", 3, 1, 3, 3},
  {"The Ghostly Bride", 4, 0, 2, 1},
  {"The Bloody Butcher", 5, 1, 3, 3}
};

void haunt_house() {
  srand(time(NULL));

  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].is_active) {
      int destination = rand() % 5 + 1;

      switch (ghosts[i].movement_speed) {
        case 1:
          printf("Ghost %s is slowly moving to room %d...\n", ghosts[i].name, destination);
          break;
        case 2:
          printf("Ghost %s is moving quickly to room %d...\n", ghosts[i].name, destination);
          break;
        case 3:
          printf("Ghost %s is frantically moving to room %d...\n", ghosts[i].name, destination);
          break;
      }

      ghosts[i].room_num = destination;
    }
  }

  printf("The house is haunted...\n");
}

int main() {
  haunt_house();

  return 0;
}
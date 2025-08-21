//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5
#define MAX_SOUNDS 10

typedef struct Ghost {
  char name[20];
  int sound_index;
  int location_x;
  int location_y;
  int active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void generate_ghosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = 'A' + i;
    ghosts[i].sound_index = rand() % MAX_SOUNDS;
    ghosts[i].location_x = rand() % 10;
    ghosts[i].location_y = rand() % 10;
    ghosts[i].active = 1;
  }
}

void simulate_haunted_house() {
  generate_ghosts();

  while (1) {
    // Check if any ghosts are active
    for (int i = 0; i < MAX_GHOSTS; i++) {
      if (ghosts[i].active) {
        // Make the ghost move
        ghosts[i].location_x = rand() % 10;
        ghosts[i].location_y = rand() % 10;

        // Play the ghost's sound
        printf("Sound: %s\n", ghosts[i].name);
      }
    }

    // Pause for a random amount of time
    sleep(rand() % 5);
  }
}

int main() {
  simulate_haunted_house();

  return 0;
}
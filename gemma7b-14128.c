//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SOUNDS 5
#define MAX_GOATS 10

typedef struct Ghost {
  char name[20];
  int sound_id;
  int location_x;
  int location_y;
  int direction;
  int speed;
} Ghost;

Ghost ghosts[MAX_GOATS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GOATS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].sound_id = -1;
    ghosts[i].location_x = -1;
    ghosts[i].location_y = -1;
    ghosts[i].direction = -1;
    ghosts[i].speed = -1;
  }
}

void spawnGhosts() {
  for (int i = 0; i < MAX_GOATS; i++) {
    ghosts[i].name[0] = 'A' + i;
    ghosts[i].sound_id = rand() % MAX_SOUNDS;
    ghosts[i].location_x = rand() % 10;
    ghosts[i].location_y = rand() % 10;
    ghosts[i].direction = rand() % 4;
    ghosts[i].speed = rand() % 3;
  }
}

void updateGhosts() {
  for (int i = 0; i < MAX_GOATS; i++) {
    switch (ghosts[i].direction) {
      case 0:
        ghosts[i].location_x++;
        break;
      case 1:
        ghosts[i].location_y++;
        break;
      case 2:
        ghosts[i].location_x--;
        break;
      case 3:
        ghosts[i].location_y--;
        break;
    }

    ghosts[i].location_x = (ghosts[i].location_x < 0) ? 0 : ghosts[i].location_x;
    ghosts[i].location_y = (ghosts[i].location_y < 0) ? 0 : ghosts[i].location_y;
  }
}

void playSounds() {
  for (int i = 0; i < MAX_SOUNDS; i++) {
    if (ghosts[i].sound_id == -1) continue;
    printf("Sound %d playing...\n", ghosts[i].sound_id);
  }
}

int main() {
  initializeGhosts();
  spawnGhosts();
  updateGhosts();
  playSounds();

  return 0;
}
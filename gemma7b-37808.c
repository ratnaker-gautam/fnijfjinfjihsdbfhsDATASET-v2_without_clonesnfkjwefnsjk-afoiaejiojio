//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10
#define GHOST_SOUND_FILE "ghost_sound.wav"
#define GHOST_MOVEMENT_FILE "ghost_movement.wav"

struct Ghost {
  char name[20];
  int room_num;
  int is_active;
  float x, y, z;
  time_t last_move_time;
};

void move_ghost(struct Ghost *ghost) {
  // Generate a random direction
  int direction = rand() % 4;

  // Update the ghost's position
  switch (direction) {
    case 0:
      ghost->x++;
      break;
    case 1:
      ghost->x--;
      break;
    case 2:
      ghost->y++;
      break;
    case 3:
      ghost->y--;
      break;
  }

  // Update the ghost's last move time
  ghost->last_move_time = time(NULL);
}

void scare_ghost(struct Ghost *ghost) {
  // Play a sound effect
  system("play " GHOST_SOUND_FILE);

  // Make the ghost move faster
  ghost->is_active = 1;
  move_ghost(ghost);
}

int main() {
  // Create an array of ghosts
  struct Ghost ghosts[MAX_GHOSTS];

  // Initialize the ghosts
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room_num = -1;
    ghosts[i].is_active = 0;
    ghosts[i].x = -1.0f;
    ghosts[i].y = -1.0f;
    ghosts[i].z = -1.0f;
    ghosts[i].last_move_time = time(NULL);
  }

  // Start the game loop
  while (1) {
    // Check if any ghosts are active
    for (int i = 0; i < MAX_GHOSTS; i++) {
      if (ghosts[i].is_active) {
        move_ghost(&ghosts[i]);
        scare_ghost(&ghosts[i]);
      }
    }

    // Sleep for a while
    sleep(1);
  }

  return 0;
}
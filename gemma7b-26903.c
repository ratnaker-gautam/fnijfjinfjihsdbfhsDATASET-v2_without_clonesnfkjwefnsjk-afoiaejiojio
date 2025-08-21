//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: complex
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define MAX_GHOSTS 10
#define GHOST_SOUNDS_FILE "sounds/ghosts.wav"
#define HALLWAY_SOUNDS_FILE "sounds/hallway.wav"
#define DOOR_SOUNDS_FILE "sounds/door.wav"

typedef struct Ghost {
  char name[20];
  int room;
  int sound_index;
  int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room = -1;
    ghosts[i].sound_index = -1;
    ghosts[i].is_active = 0;
  }
}

void addGhost(char *name, int room, int sound_index) {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].name[0] == '\0') {
      strcpy(ghosts[i].name, name);
      ghosts[i].room = room;
      ghosts[i].sound_index = sound_index;
      ghosts[i].is_active = 1;
      return;
    }
  }

  printf("Error: No room for ghost.\n");
}

void activateGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].is_active) {
      ghosts[i].is_active = 0;
      printf("%s has moved to another room.\n", ghosts[i].name);
    }
  }
}

int main() {
  initializeGhosts();

  addGhost("Alice", 1, 0);
  addGhost("Bob", 2, 1);
  addGhost("Charlie", 3, 2);

  activateGhosts();

  return 0;
}
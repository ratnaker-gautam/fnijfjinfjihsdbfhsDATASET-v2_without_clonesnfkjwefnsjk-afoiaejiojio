//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
  char name[20];
  int room;
  int mood;
  int actions;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room = -1;
    ghosts[i].mood = -1;
    ghosts[i].actions = 0;
  }
}

void addGhost(char *name, int room, int mood, int actions) {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].name[0] == '\0') {
      strcpy(ghosts[i].name, name);
      ghosts[i].room = room;
      ghosts[i].mood = mood;
      ghosts[i].actions = actions;
      return;
    }
  }
  printf("Error: No more ghosts can be added.\n");
}

void scareGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].name[0] != '\0') {
      int action = ghosts[i].actions;
      switch (action) {
        case 0:
          printf("%s whispers secrets in your ear.\n", ghosts[i].name);
          break;
        case 1:
          printf("%s knocks on the wall.\n", ghosts[i].name);
          break;
        case 2:
          printf("%s tries to open the door.\n", ghosts[i].name);
          break;
        case 3:
          printf("%s appears in front of you.\n", ghosts[i].name);
          break;
      }
    }
  }
}

int main() {
  initializeGhosts();
  addGhost("The Pale One", 1, 2, 0);
  addGhost("The Blood Countess", 3, 0, 1);
  addGhost("The Hungry Ghost", 5, 1, 2);
  scareGhosts();

  return 0;
}
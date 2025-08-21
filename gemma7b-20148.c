//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room;
  int type;
  int active;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Mr. Jones", 1, 1, 1},
  {"Miss Mary", 2, 2, 1},
  {"Mr. Smith", 3, 3, 1},
  {"Mrs. Brown", 4, 4, 1},
  {"The Phantom", 5, 5, 1}
};

void moveGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].active = 1;
    switch (ghosts[i].room) {
      case 1:
        ghosts[i].room = 2;
        break;
      case 2:
        ghosts[i].room = 3;
        break;
      case 3:
        ghosts[i].room = 4;
        break;
      case 4:
        ghosts[i].room = 5;
        break;
      case 5:
        ghosts[i].room = 1;
        break;
    }
    ghosts[i].active = 0;
  }
}

int main() {
  srand(time(NULL));
  moveGhosts();

  for (int i = 0; i < MAX_GHOSTS; i++) {
    printf("%s is in room %d.\n", ghosts[i].name, ghosts[i].room);
  }

  return 0;
}
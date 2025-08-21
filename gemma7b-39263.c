//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_GHOULS 5

typedef struct Ghost {
  char name[20];
  int room_num;
  int is_active;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initialize_ghosts() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].room_num = -1;
    ghosts[i].is_active = 0;
  }
}

void add_ghost(char *name, int room_num) {
  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].name[0] == '\0') {
      strcpy(ghosts[i].name, name);
      ghosts[i].room_num = room_num;
      ghosts[i].is_active = 1;
      return;
    }
  }

  printf("Error: No more ghosts can be added.\n");
}

void haunt_house() {
  for (int i = 0; i < MAX_GHOULS; i++) {
    if (ghosts[i].is_active) {
      printf("Ghost: %s, room: %d\n", ghosts[i].name, ghosts[i].room_num);
    }
  }
}

int main() {
  initialize_ghosts();

  add_ghost("Mr. Jones", 1);
  add_ghost("Mrs. Smith", 2);
  add_ghost("Mr. Brown", 3);

  haunt_house();

  return 0;
}
//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room_num;
  int spirit_level;
  int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Mr. Bartholomew", 1, 3, 1},
  {"Ms. Amelia", 2, 2, 1},
  {"Mr. Henderson", 3, 1, 0},
  {"Ms. Johnson", 4, 2, 0},
  {"Mr. Smith", 5, 3, 0}
};

void haunt_house(void) {
  int i, j, k;
  time_t t;

  for (i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].is_active) {
      printf("The spirit of %s has awakened!\n", ghosts[i].name);

      t = time(NULL);
      srand(t);

      for (j = 0; j < ghosts[i].spirit_level; j++) {
        k = rand() % 4;

        switch (k) {
          case 0:
            printf("%s is wandering the halls.\n", ghosts[i].name);
            break;
          case 1:
            printf("%s is moaning.\n", ghosts[i].name);
            break;
          case 2:
            printf("%s is flickering the lights.\n", ghosts[i].name);
            break;
          case 3:
            printf("%s is opening and closing doors.\n", ghosts[i].name);
            break;
        }
      }

      printf("The spirit of %s has returned to its slumber.\n", ghosts[i].name);
    }
  }
}

int main(void) {
  haunt_house();

  return 0;
}
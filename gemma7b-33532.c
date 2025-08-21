//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GHOST_COUNT 5

typedef struct Ghost {
  char name[20];
  int room;
  int type;
  int mood;
} Ghost;

Ghost ghosts[GHOST_COUNT] = {
  {"Mortimer", 1, 1, 3},
  {"Agatha", 2, 2, 2},
  {"Barnabus", 3, 3, 1},
  {"Beatrice", 4, 2, 4},
  {"Bertram", 5, 1, 2}
};

void haunt(int room) {
  for (int i = 0; i < GHOST_COUNT; i++) {
    if (ghosts[i].room == room) {
      switch (ghosts[i].type) {
        case 1:
          printf("You hear a creepy giggle.\n");
          break;
        case 2:
          printf("You smell a burning candle.\n");
          break;
        case 3:
          printf("You see a ghostly figure hovering near you.\n");
          break;
        case 4:
          printf("You hear a disembodied voice whispering your name.\n");
          break;
      }
    }
  }
}

int main() {
  time_t t = time(NULL);
  srand(t);

  int room = rand() % 5 + 1;

  haunt(room);

  return 0;
}
//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room_num;
  int fear_factor;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Mary", 1, 8},
  {"John", 2, 6},
  {"Alice", 3, 4},
  {"Bob", 4, 2},
  {"Tom", 5, 1}
};

int main() {
  int i, j;
  srand(time(NULL));

  for (i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].room_num = rand() % 5 + 1;
  }

  printf("Welcome to the Haunted House!\n");
  printf("Prepare for a spooky adventure...\n");

  for (i = 0; i < MAX_GHOSTS; i++) {
    printf("Ghost name: %s\n", ghosts[i].name);
    printf("Room number: %d\n", ghosts[i].room_num);
  }

  printf("Your current room number is: %d\n", rand() % 5 + 1);

  if (rand() % 2) {
    printf("Suddenly, a ghostly hand grabs you...\n");
  }

  if (rand() % 3) {
    printf("You hear footsteps in the hallway...\n");
  }

  if (rand() % 4) {
    printf("A cold wind blows through the house...\n");
  }

  printf("Thank you for visiting the Haunted House!\n");
  return 0;
}
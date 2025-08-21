//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
  char name[20];
  int room;
  int activity;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Mary", 1, 3},
  {"John", 2, 2},
  {"Anna", 3, 1},
  {"Tom", 4, 4},
  {"Alice", 5, 3},
  {"Bob", 6, 2},
  {"Susan", 7, 1},
  {"David", 8, 4},
  {"Sarah", 9, 3},
  {"Ethan", 10, 2}
};

int main() {
  srand(time(NULL));

  // Choose a random ghost
  int ghost_index = rand() % MAX_GHOSTS;

  // Create a haunted house
  int haunted_house = ghosts[ghost_index].room;

  // Display the haunted house
  printf("The haunted house is room %d.\n", haunted_house);

  // Simulate ghostly activity
  switch (ghosts[ghost_index].activity) {
    case 1:
      printf("You hear footsteps in the hallway.\n");
      break;
    case 2:
      printf("You see a flickering light.\n");
      break;
    case 3:
      printf("You smell a faint scent of roses.\n");
      break;
    case 4:
      printf("You hear a voice calling your name.\n");
      break;
  }

  return 0;
}
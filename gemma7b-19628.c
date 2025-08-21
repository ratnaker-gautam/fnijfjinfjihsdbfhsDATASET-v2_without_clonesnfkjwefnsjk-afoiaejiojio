//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void HauntedHouse(int seed) {
  srand(seed);
  int i, j, k, l, r, ghosts, walls, rooms, items, currentRoom;
  ghosts = rand() % 5 + 1;
  walls = rand() % 10 + 1;
  rooms = rand() % 15 + 1;
  items = rand() % 20 + 1;
  currentRoom = rand() % rooms + 1;

  // Create the haunted house layout
  for (i = 0; i < walls; i++) {
    for (j = 0; j < rooms; j++) {
      if (rand() % 2 == 0) {
        printf("W");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }

  // Place the ghosts
  for (k = 0; k < ghosts; k++) {
    l = rand() % rooms;
    r = rand() % rooms;
    printf("G");
    printf("%d-%d ", l, r);
  }

  // Place the items
  for (i = 0; i < items; i++) {
    l = rand() % rooms;
    printf("I");
    printf("%d ", l);
  }

  // Move the player to a random room
  currentRoom = rand() % rooms + 1;

  // Display the current room
  printf("You are in room %d.", currentRoom);

  // Check if the player is in a room with a ghost
  for (k = 0; k < ghosts; k++) {
    if (currentRoom == l) {
      printf("The ghost is here!");
    }
  }

  // Check if the player found an item
  for (i = 0; i < items; i++) {
    if (currentRoom == l) {
      printf("You found an item!");
    }
  }

  // End the game
  printf("Thank you for playing the Haunted House Simulator!");
}

int main() {
  HauntedHouse(time(NULL));
  return 0;
}
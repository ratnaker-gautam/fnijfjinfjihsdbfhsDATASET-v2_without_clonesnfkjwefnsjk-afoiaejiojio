//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Warehouse management system in a cyberpunk style.

// The warehouse is a 2D array of items.
char warehouse[10][10];

// The player is a struct with an inventory and a location.
struct player {
  char inventory[10];
  int location[2];
};

// The game loop.
int main() {
  // Initialize the warehouse.
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      warehouse[i][j] = ' ';
    }
  }

  // Initialize the player.
  struct player player;
  player.inventory[0] = '\0';
  player.location[0] = 0;
  player.location[1] = 0;

  // Game loop.
  while (1) {
    // Display the warehouse.
    for (int i = 0; i < 10; i++) {
      for (int j = 0; j < 10; j++) {
        printf("%c", warehouse[i][j]);
      }
      printf("\n");
    }

    // Display the player's inventory.
    printf("Inventory: %s\n", player.inventory);

    // Get the player's input.
    char input[10];
    scanf("%s", input);

    // Move the player.
    if (strcmp(input, "w") == 0) {
      player.location[0]--;
    } else if (strcmp(input, "s") == 0) {
      player.location[0]++;
    } else if (strcmp(input, "a") == 0) {
      player.location[1]--;
    } else if (strcmp(input, "d") == 0) {
      player.location[1]++;
    }

    // Check if the player is on an item.
    if (warehouse[player.location[0]][player.location[1]] != ' ') {
      // Add the item to the player's inventory.
      strcat(player.inventory, &warehouse[player.location[0]][player.location[1]]);

      // Remove the item from the warehouse.
      warehouse[player.location[0]][player.location[1]] = ' ';
    }
  }

  return 0;
}
//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: paranoid
/*
 * Haunted House Simulator in a paranoid style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent a player
typedef struct {
  int health;
  int sanity;
  int inventory[10];
} Player;

// Structure to represent a haunted house room
typedef struct {
  char name[30];
  int health;
  int sanity;
  int item;
  int item_type;
} Room;

// Array of rooms in the haunted house
Room rooms[] = {
  {"Living Room", 100, 100, 1, 1},
  {"Kitchen", 100, 100, 2, 2},
  {"Bathroom", 100, 100, 3, 3},
  {"Bedroom", 100, 100, 4, 4},
  {"Attic", 100, 100, 5, 5},
  {"Basement", 100, 100, 6, 6}
};

// Function to simulate a haunted house encounter
void haunted_house(Player *player) {
  // Choose a random room to enter
  int room_index = rand() % 6;
  Room *room = &rooms[room_index];

  // Print the room name and description
  printf("You enter room %s\n", room->name);
  printf("Health: %d\n", player->health);
  printf("Sanity: %d\n", player->sanity);

  // Simulate a random encounter
  int encounter = rand() % 3;
  if (encounter == 0) {
    // Ghost encounter
    printf("You encounter a ghost!\n");
    player->health -= 10;
    player->sanity -= 10;
  } else if (encounter == 1) {
    // Item encounter
    printf("You find an item: ");
    if (room->item_type == 1) {
      printf("Health Potion\n");
      player->inventory[0] = room->item;
    } else if (room->item_type == 2) {
      printf("Sanity Potion\n");
      player->inventory[1] = room->item;
    } else {
      printf("Key\n");
      player->inventory[2] = room->item;
    }
  } else {
    // No encounter
    printf("Nothing special happens...\n");
  }
}

// Main function
int main() {
  // Initialize the player
  Player player;
  player.health = 100;
  player.sanity = 100;

  // Loop until the player is dead or insane
  while (player.health > 0 && player.sanity > 0) {
    // Simulate a haunted house encounter
    haunted_house(&player);

    // Check if the player has reached the end of the haunted house
    if (player.inventory[2] == 6) {
      printf("You have escaped the haunted house!\n");
      break;
    }
  }

  // Print the final health and sanity
  printf("Final Health: %d\n", player.health);
  printf("Final Sanity: %d\n", player.sanity);

  return 0;
}
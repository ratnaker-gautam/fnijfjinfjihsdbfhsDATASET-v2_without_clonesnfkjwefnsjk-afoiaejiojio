//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and items
#define MAX_ROOMS 20
#define MAX_ITEMS 10

// Define the structure of a room
typedef struct room {
  char* name;
  char* description;
  int north;
  int south;
  int east;
  int west;
  int item;
} room;

// Define the structure of an item
typedef struct item {
  char* name;
  char* description;
} item;

// Create the rooms
room rooms[MAX_ROOMS] = {
  {"Foyer", "You are in a small foyer with a door to the north.", 1, -1, -1, -1, -1},
  {"Living Room", "You are in a cozy living room with a fireplace to the north and a door to the east.", 2, 0, 3, -1, -1},
  {"Dining Room", "You are in a formal dining room with a table and chairs to the north.", -1, 0, -1, 2, -1},
  {"Kitchen", "You are in a small kitchen with a stove and sink to the north.", -1, 0, -1, -1, 4},
  {"Bedroom", "You are in a small bedroom with a bed to the north.", -1, 0, -1, -1, -1},
  {"Bathroom", "You are in a small bathroom with a toilet and sink to the north.", -1, 0, -1, -1, -1},
  {"Secret Room", "You are in a hidden room with a treasure chest to the north.", -1, -1, -1, -1, -1},
};

// Create the items
item items[MAX_ITEMS] = {
  {"Key", "A small key that opens the door to the secret room."},
  {"Sword", "A sharp sword that can be used to fight off enemies."},
  {"Potion", "A healing potion that can be used to restore health."},
  {"Treasure", "A chest filled with gold and jewels."},
};

// The player's current location
int player_location = 0;

// The player's inventory
int player_inventory[MAX_ITEMS] = {0};

// Print the description of the current room
void print_room_description() {
  room* current_room = &rooms[player_location];
  printf("%s\n", current_room->description);
}

// Handle the player's input
void handle_input(char* input) {
  // Check if the player wants to move
  if (strcmp(input, "north") == 0) {
    if (rooms[player_location].north != -1) {
      player_location = rooms[player_location].north;
      print_room_description();
    } else {
      printf("You cannot go that way.\n");
    }
  } else if (strcmp(input, "south") == 0) {
    if (rooms[player_location].south != -1) {
      player_location = rooms[player_location].south;
      print_room_description();
    } else {
      printf("You cannot go that way.\n");
    }
  } else if (strcmp(input, "east") == 0) {
    if (rooms[player_location].east != -1) {
      player_location = rooms[player_location].east;
      print_room_description();
    } else {
      printf("You cannot go that way.\n");
    }
  } else if (strcmp(input, "west") == 0) {
    if (rooms[player_location].west != -1) {
      player_location = rooms[player_location].west;
      print_room_description();
    } else {
      printf("You cannot go that way.\n");
    }
  
  // Check if the player wants to pick up an item
  } else if (strcmp(input, "get key") == 0) {
    if (rooms[player_location].item == 0) {
      player_inventory[0] = 1;
      rooms[player_location].item = -1;
      printf("You picked up the key.\n");
    } else {
      printf("There is no key here.\n");
    }
  } else if (strcmp(input, "get sword") == 0) {
    if (rooms[player_location].item == 1) {
      player_inventory[1] = 1;
      rooms[player_location].item = -1;
      printf("You picked up the sword.\n");
    } else {
      printf("There is no sword here.\n");
    }
  } else if (strcmp(input, "get potion") == 0) {
    if (rooms[player_location].item == 2) {
      player_inventory[2] = 1;
      rooms[player_location].item = -1;
      printf("You picked up the potion.\n");
    } else {
      printf("There is no potion here.\n");
    }
  } else if (strcmp(input, "get treasure") == 0) {
    if (rooms[player_location].item == 3) {
      player_inventory[3] = 1;
      rooms[player_location].item = -1;
      printf("You picked up the treasure.\n");
    } else {
      printf("There is no treasure here.\n");
    }

  // Check if the player wants to use an item
  } else if (strcmp(input, "use key") == 0) {
    if (player_inventory[0] == 1) {
      if (rooms[player_location].north == 6) {
        rooms[player_location].north = -1;
        printf("You used the key to unlock the door to the secret room.\n");
      } else {
        printf("There is no door here to unlock.\n");
      }
    } else {
      printf("You do not have the key.\n");
    }
  } else if (strcmp(input, "use sword") == 0) {
    if (player_inventory[1] == 1) {
      printf("You brandished the sword, ready to fight off any enemies.\n");
    } else {
      printf("You do not have the sword.\n");
    }
  } else if (strcmp(input, "use potion") == 0) {
    if (player_inventory[2] == 1) {
      printf("You drank the potion, restoring your health.\n");
    } else {
      printf("You do not have the potion.\n");
    }
  }

  // Print a list of all the available commands
  printf("\nCommands:\n");
  printf("  north, south, east, west - move in a direction\n");
  printf("  get <item> - pick up an item\n");
  printf("  use <item> - use an item\n");
  printf("  quit - quit the game\n");
}

// Main game loop
int main() {
  // Print the welcome message
  printf("Welcome to the Text-Based Adventure Game!\n");

  // Print the description of the starting room
  print_room_description();

  // Get the player's input
  char input[256];
  while (1) {
    printf("> ");
    fgets(input, 256, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove the newline character from the input

    // Check if the player wants to quit
    if (strcmp(input, "quit") == 0) {
      break;
    }

    // Handle the player's input
    handle_input(input);
  }

  // Print the goodbye message
  printf("Thank you for playing!\n");

  return 0;
}
//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_DESC_LEN 256

typedef struct room {
  char *name;
  char *desc;
  struct room *north;
  struct room *east;
  struct room *south;
  struct room *west;
} room;

room rooms[MAX_ROOMS];
int num_rooms;

void init_game() {
  // Initialize the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].name = NULL;
    rooms[i].desc = NULL;
    rooms[i].north = NULL;
    rooms[i].east = NULL;
    rooms[i].south = NULL;
    rooms[i].west = NULL;
  }

  // Create the first room
  rooms[0].name = "The Foyer";
  rooms[0].desc = "You are in a small, dimly lit foyer. There is a door to the north and a door to the east.";

  // Create the second room
  rooms[1].name = "The Living Room";
  rooms[1].desc = "You are in a large, well-lit living room. There is a fireplace to the north, a couch to the east, and a door to the south.";

  // Create the third room
  rooms[2].name = "The Kitchen";
  rooms[2].desc = "You are in a small, well-equipped kitchen. There is a stove to the north, a sink to the east, and a door to the west.";

  // Create the fourth room
  rooms[3].name = "The Bedroom";
  rooms[3].desc = "You are in a small, cozy bedroom. There is a bed to the north, a dresser to the east, and a door to the south.";

  // Create the fifth room
  rooms[4].name = "The Bathroom";
  rooms[4].desc = "You are in a small, well-lit bathroom. There is a toilet to the north, a sink to the east, and a door to the west.";

  // Set the room connections
  rooms[0].north = &rooms[1];
  rooms[0].east = &rooms[2];
  rooms[1].south = &rooms[0];
  rooms[1].north = &rooms[3];
  rooms[1].east = &rooms[4];
  rooms[2].west = &rooms[0];
  rooms[3].south = &rooms[1];
  rooms[4].east = &rooms[1];
  rooms[4].west = &rooms[2];

  // Set the number of rooms
  num_rooms = 5;
}

void describe_room(room *room) {
  printf("%s\n", room->name);
  printf("%s\n", room->desc);
}

int main() {
  // Initialize the game
  init_game();

  // Get the player's starting room
  room *current_room = &rooms[0];

  // Main game loop
  while (1) {
    // Describe the current room
    describe_room(current_room);

    // Get the player's input
    char input[256];
    printf("> ");
    fgets(input, sizeof(input), stdin);

    // Parse the player's input
    char *command = strtok(input, " ");
    char *argument = strtok(NULL, " ");

    // Handle the player's input
    if (strcmp(command, "go") == 0) {
      // Check if the player is trying to move to a valid room
      if (argument != NULL) {
        if (strcmp(argument, "north") == 0) {
          if (current_room->north != NULL) {
            current_room = current_room->north;
          } else {
            printf("There is no door to the north.\n");
          }
        } else if (strcmp(argument, "east") == 0) {
          if (current_room->east != NULL) {
            current_room = current_room->east;
          } else {
            printf("There is no door to the east.\n");
          }
        } else if (strcmp(argument, "south") == 0) {
          if (current_room->south != NULL) {
            current_room = current_room->south;
          } else {
            printf("There is no door to the south.\n");
          }
        } else if (strcmp(argument, "west") == 0) {
          if (current_room->west != NULL) {
            current_room = current_room->west;
          } else {
            printf("There is no door to the west.\n");
          }
        }
      }
    } else if (strcmp(command, "quit") == 0) {
      // Exit the game
      break;
    } else {
      // Print an error message
      printf("Invalid command.\n");
    }
  }

  return 0;
}
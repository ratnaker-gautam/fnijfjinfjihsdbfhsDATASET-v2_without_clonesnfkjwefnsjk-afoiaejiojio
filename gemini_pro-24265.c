//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10

typedef struct {
  char *name;
  char *description;
  int num_exits;
  int exits[MAX_ROOMS];
} Room;

Room rooms[MAX_ROOMS];

int current_room;

void init_game() {
  // Create the rooms
  rooms[0].name = "The Entrance Hall";
  rooms[0].description = "You are standing in a large, open hall. There are doors to the north, east, and west.";
  rooms[0].num_exits = 3;
  rooms[0].exits[0] = 1;
  rooms[0].exits[1] = 2;
  rooms[0].exits[2] = 3;

  rooms[1].name = "The North Room";
  rooms[1].description = "You are in a small, dark room. There is a door to the south.";
  rooms[1].num_exits = 1;
  rooms[1].exits[0] = 0;

  rooms[2].name = "The East Room";
  rooms[2].description = "You are in a large, bright room. There are doors to the west and south.";
  rooms[2].num_exits = 2;
  rooms[2].exits[0] = 0;
  rooms[2].exits[1] = 4;

  rooms[3].name = "The West Room";
  rooms[3].description = "You are in a small, cozy room. There are doors to the east and south.";
  rooms[3].num_exits = 2;
  rooms[3].exits[0] = 0;
  rooms[3].exits[1] = 5;

  rooms[4].name = "The South Room";
  rooms[4].description = "You are in a large, open room. There are doors to the north and west.";
  rooms[4].num_exits = 2;
  rooms[4].exits[0] = 2;
  rooms[4].exits[1] = 6;

  rooms[5].name = "The Secret Room";
  rooms[5].description = "You are in a small, hidden room. There is a door to the north.";
  rooms[5].num_exits = 1;
  rooms[5].exits[0] = 3;

  rooms[6].name = "The Exit";
  rooms[6].description = "You are standing outside the castle. You have escaped!";
  rooms[6].num_exits = 0;

  // Set the current room to the Entrance Hall
  current_room = 0;
}

void print_room() {
  // Print the room's name and description
  printf("%s\n", rooms[current_room].name);
  printf("%s\n", rooms[current_room].description);

  // Print the room's exits
  printf("Exits:");
  for (int i = 0; i < rooms[current_room].num_exits; i++) {
    printf(" %s", rooms[rooms[current_room].exits[i]].name);
  }
  printf("\n");
}

void process_input() {
  // Get the player's input
  char input[100];
  printf("> ");
  fgets(input, sizeof(input), stdin);

  // Parse the input
  char *command = strtok(input, " ");
  char *argument = strtok(NULL, " ");

  // Process the command
  if (strcmp(command, "go") == 0) {
    // Check if the argument is a valid exit
    int exit = -1;
    for (int i = 0; i < rooms[current_room].num_exits; i++) {
      if (strcmp(argument, rooms[rooms[current_room].exits[i]].name) == 0) {
        exit = rooms[current_room].exits[i];
        break;
      }
    }

    // If the argument is a valid exit, move to that room
    if (exit != -1) {
      current_room = exit;
    } else {
      printf("Invalid exit\n");
    }
  } else if (strcmp(command, "quit") == 0) {
    // Quit the game
    exit(0);
  } else {
    // Print an error message
    printf("Invalid command\n");
  }
}

int main() {
  // Initialize the game
  init_game();

  // Print the welcome message
  printf("Welcome to the Castle Adventure Game!\n");

  // Main game loop
  while (1) {
    // Print the current room
    print_room();

    // Process the player's input
    process_input();
  }

  return 0;
}
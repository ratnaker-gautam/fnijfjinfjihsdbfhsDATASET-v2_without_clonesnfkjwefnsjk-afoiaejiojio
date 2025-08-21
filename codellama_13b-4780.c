//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: grateful
/*
 * Haunted House Simulator
 *
 * Written by [Your Name]
 *
 * This program simulates a haunted house and allows the user to explore it.
 * The house has several rooms, each with its own unique features and challenges.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_DOORS 5

// Structures to represent the rooms and doors
typedef struct {
  char* name;
  char* description;
  char* challenges;
} Room;

typedef struct {
  char* name;
  char* description;
  int leads_to;
} Door;

// Global variables
Room rooms[MAX_ROOMS];
Door doors[MAX_DOORS];
int num_rooms = 0;
int num_doors = 0;

// Functions to initialize the rooms and doors
void init_rooms() {
  // Initialize the rooms
  rooms[0] = (Room){"Entrance", "The entrance to the haunted house.", ""};
  rooms[1] = (Room){"Living Room", "A cozy living room with a fireplace.", "You hear strange noises coming from the corner."};
  rooms[2] = (Room){"Kitchen", "A messy kitchen with dirty dishes and pots.", "You smell the smell of something burning."};
  rooms[3] = (Room){"Bedroom", "A dark and creepy bedroom with a strange bed.", "You hear footsteps coming from the bed."};
  rooms[4] = (Room){"Attic", "A dusty attic with old trunks and boxes.", "You hear a strange whispering sound coming from the trunks."};
  num_rooms = 5;
}

void init_doors() {
  // Initialize the doors
  doors[0] = (Door){"Entrance to Living Room", "A creaky door that leads to the living room.", 1};
  doors[1] = (Door){"Entrance to Kitchen", "A door that leads to the kitchen.", 2};
  doors[2] = (Door){"Entrance to Bedroom", "A door that leads to the bedroom.", 3};
  doors[3] = (Door){"Entrance to Attic", "A door that leads to the attic.", 4};
  doors[4] = (Door){"Exit", "A door that leads to the outside world.", 0};
  num_doors = 5;
}

// Function to simulate a haunted house
void simulate_house() {
  // Initialize the rooms and doors
  init_rooms();
  init_doors();

  // Start the simulation
  int current_room = 0;
  while (current_room != 0) {
    // Display the current room
    printf("You are in %s.\n", rooms[current_room].name);
    printf("%s\n", rooms[current_room].description);
    printf("%s\n", rooms[current_room].challenges);

    // Allow the user to move to a new room
    printf("Which door do you want to open?\n");
    int door_choice = 0;
    while (door_choice < 1 || door_choice > num_doors) {
      printf("Door %d: %s\n", door_choice, doors[door_choice - 1].name);
      scanf("%d", &door_choice);
    }

    // Check if the door leads to a new room
    if (doors[door_choice - 1].leads_to == 0) {
      // The user has reached the exit
      printf("You have left the haunted house.\n");
      current_room = 0;
    } else {
      // The user has moved to a new room
      current_room = doors[door_choice - 1].leads_to;
    }
  }
}

// Main function
int main() {
  // Simulate the haunted house
  simulate_house();

  return 0;
}
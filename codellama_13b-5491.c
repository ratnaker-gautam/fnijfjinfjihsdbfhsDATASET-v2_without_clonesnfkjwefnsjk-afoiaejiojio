//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROOMS 10
#define MAX_DESCRIPTION_LENGTH 100

// Structure to represent a room in the haunted house
typedef struct {
  char name[MAX_DESCRIPTION_LENGTH];
  int ghost_type;
  int ghost_health;
  int ghost_anger;
  int ghost_attack;
} Room;

// Array of rooms in the haunted house
Room rooms[NUM_ROOMS] = {
  {"Kitchen", 0, 100, 0, 10},
  {"Living Room", 0, 100, 0, 10},
  {"Bedroom", 0, 100, 0, 10},
  {"Bathroom", 0, 100, 0, 10},
  {"Garage", 0, 100, 0, 10},
  {"Basement", 0, 100, 0, 10},
  {"Attic", 0, 100, 0, 10},
  {"Backyard", 0, 100, 0, 10},
  {"Forest", 0, 100, 0, 10},
  {"Cemetery", 0, 100, 0, 10}
};

// Function to display the current state of the haunted house
void display_state() {
  for (int i = 0; i < NUM_ROOMS; i++) {
    printf("Room %d: %s (%d health, %d anger, %d attack)\n", i, rooms[i].name, rooms[i].ghost_health, rooms[i].ghost_anger, rooms[i].ghost_attack);
  }
}

// Function to move a ghost to a new room
void move_ghost(int ghost_index, int new_room_index) {
  rooms[ghost_index].ghost_health = 0;
  rooms[ghost_index].ghost_anger = 0;
  rooms[ghost_index].ghost_attack = 0;
  rooms[new_room_index].ghost_health = 100;
  rooms[new_room_index].ghost_anger = 0;
  rooms[new_room_index].ghost_attack = 10;
}

// Function to make a ghost angry
void make_angry(int ghost_index) {
  rooms[ghost_index].ghost_health = 0;
  rooms[ghost_index].ghost_anger = 100;
  rooms[ghost_index].ghost_attack = 10;
}

// Function to make a ghost healthy
void make_healthy(int ghost_index) {
  rooms[ghost_index].ghost_health = 100;
  rooms[ghost_index].ghost_anger = 0;
  rooms[ghost_index].ghost_attack = 10;
}

// Function to make a ghost attack
void make_attack(int ghost_index) {
  rooms[ghost_index].ghost_health = 0;
  rooms[ghost_index].ghost_anger = 0;
  rooms[ghost_index].ghost_attack = 100;
}

// Main function
int main() {
  srand(time(NULL));
  display_state();
  int move_index = rand() % NUM_ROOMS;
  int target_index = rand() % NUM_ROOMS;
  while (rooms[target_index].ghost_health > 0) {
    if (rooms[move_index].ghost_health == 0) {
      make_healthy(move_index);
    }
    if (rooms[move_index].ghost_anger > 0) {
      make_angry(move_index);
    }
    if (rooms[move_index].ghost_attack > 0) {
      make_attack(move_index);
    }
    move_ghost(move_index, target_index);
    display_state();
  }
  printf("The ghost has been defeated!\n");
  return 0;
}
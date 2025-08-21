//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: rigorous
/*
 * C Haunted House Simulator
 *
 * A rigorous C program to simulate a haunted house experience.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a haunted house room
typedef struct {
  int room_number;
  char room_name[20];
  int ghost_count;
} Room;

// Array of rooms in the haunted house
Room rooms[10] = {
  {1, "Entrance", 2},
  {2, "Dining Room", 3},
  {3, "Kitchen", 4},
  {4, "Living Room", 5},
  {5, "Bedroom", 6},
  {6, "Bathroom", 7},
  {7, "Attic", 8},
  {8, "Basement", 9},
  {9, "Garden", 10},
  {10, "Cellar", 11}
};

// Function to simulate a ghost encounter
void ghost_encounter() {
  int ghost_count = rand() % 10 + 1;
  printf("You hear strange noises and see %d ghosts in the room.\n", ghost_count);
}

// Function to simulate a haunted house experience
void haunted_house_experience() {
  // Initialize the random seed
  srand(time(NULL));

  // Simulate the experience
  for (int i = 0; i < 10; i++) {
    // Enter a room
    printf("You enter room %d, %s.\n", rooms[i].room_number, rooms[i].room_name);

    // Simulate a ghost encounter
    ghost_encounter();

    // Leave the room
    printf("You leave room %d, %s.\n", rooms[i].room_number, rooms[i].room_name);
  }
}

// Main function
int main() {
  // Simulate the haunted house experience
  haunted_house_experience();

  // Exit the program
  return 0;
}
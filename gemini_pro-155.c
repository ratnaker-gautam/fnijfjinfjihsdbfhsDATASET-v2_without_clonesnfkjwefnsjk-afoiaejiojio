//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_DRONES 10

// Initialize drone positions
int drones[MAX_DRONES][3] = {0}; // [x, y, z]

// Initialize the drone's heading
int drone_headings[MAX_DRONES] = {0}; // [0: North, 1: East, 2: South, 3: West]

// Initialize the program state
int running = 1;

// Function to generate a random drone position
void generate_drone_position(int drone_id) {
  // Generate random coordinates within a 10x10x10 cube
  drones[drone_id][0] = rand() % 10;
  drones[drone_id][1] = rand() % 10;
  drones[drone_id][2] = rand() % 10;
}

// Function to generate a random drone heading
void generate_drone_heading(int drone_id) {
  // Generate a random heading from 0 to 3
  drone_headings[drone_id] = rand() % 4;
}

// Function to print the current drone positions
void print_drone_positions() {
  for (int i = 0; i < MAX_DRONES; i++) {
    printf("Drone %d: (%d, %d, %d)\n", i, drones[i][0], drones[i][1], drones[i][2]);
  }
}

// Function to move a drone forward
void move_drone_forward(int drone_id) {
  // Get the current drone position
  int x = drones[drone_id][0];
  int y = drones[drone_id][1];
  int z = drones[drone_id][2];

  // Get the current drone heading
  int heading = drone_headings[drone_id];

  // Move the drone forward in the current heading
  switch (heading) {
    case 0: // North
      drones[drone_id][2] += 1;
      break;
    case 1: // East
      drones[drone_id][0] += 1;
      break;
    case 2: // South
      drones[drone_id][2] -= 1;
      break;
    case 3: // West
      drones[drone_id][0] -= 1;
      break;
  }
}

// Function to turn a drone left
void turn_drone_left(int drone_id) {
  // Get the current drone heading
  int heading = drone_headings[drone_id];

  // Turn the drone left by decrementing the heading
  drone_headings[drone_id] = (heading - 1 + 4) % 4;
}

// Function to turn a drone right
void turn_drone_right(int drone_id) {
  // Get the current drone heading
  int heading = drone_headings[drone_id];

  // Turn the drone right by incrementing the heading
  drone_headings[drone_id] = (heading + 1) % 4;
}

// Function to handle input from the user
void handle_input(char input) {
  switch (input) {
    case 'w':
      // Move all drones forward
      for (int i = 0; i < MAX_DRONES; i++) {
        move_drone_forward(i);
      }
      break;
    case 'a':
      // Turn all drones left
      for (int i = 0; i < MAX_DRONES; i++) {
        turn_drone_left(i);
      }
      break;
    case 'd':
      // Turn all drones right
      for (int i = 0; i < MAX_DRONES; i++) {
        turn_drone_right(i);
      }
      break;
    case 'q':
      // Quit the program
      running = 0;
      break;
  }
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Generate random drone positions and headings
  for (int i = 0; i < MAX_DRONES; i++) {
    generate_drone_position(i);
    generate_drone_heading(i);
  }

  // Print the initial drone positions
  print_drone_positions();

  // Loop until the user quits the program
  while (running) {
    // Get input from the user
    char input;
    scanf(" %c", &input);

    // Handle the input
    handle_input(input);

    // Print the current drone positions
    print_drone_positions();
  }

  // Exit the program
  return 0;
}
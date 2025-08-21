//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define NUM_FLOORS  10
#define NUM_ELEVATORS  2

typedef struct {
  int floor;
  int direction;
  int num_passengers;
  int capacity;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

// Initialize the elevator simulation
void init_simulation() {
  // Initialize the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = 1;
    elevators[i].num_passengers = 0;
    elevators[i].capacity = 5;
  }
}

// Run the elevator simulation
void run_simulation() {
  while (1) {
    // Check for any new passengers
    for (int i = 0; i < NUM_FLOORS; i++) {
      if (rand() % 10 == 0) {
        // Pick a random elevator
        int elevator_index = rand() % NUM_ELEVATORS;
        // Add the passenger to the elevator
        elevators[elevator_index].num_passengers++;
        elevators[elevator_index].direction = -1;
      }
      // Move the elevators
      for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].direction == 1) {
          elevators[i].floor++;
        } else if (elevators[i].direction == -1) {
          elevators[i].floor--;
        }
        // Check if the elevator has reached its destination
        if (elevators[i].floor == elevators[i].direction) {
          elevators[i].direction = 0;
        }
        // Check if the elevator is full
        if (elevators[i].num_passengers == elevators[i].capacity) {
          elevators[i].direction = 0;
        }
        // Print the elevator status
        printf("Elevator %d:\n", i);
        printf("  Floor: %d\n", elevators[i].floor);
        printf("  Direction: %d\n", elevators[i].direction);
        printf("  Num passengers: %d\n", elevators[i].num_passengers);
        printf("  Capacity: %d\n\n", elevators[i].capacity);
      }
      // Sleep for a bit
      usleep(100000);
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));
  // Initialize the elevator simulation
  init_simulation();
  // Run the elevator simulation
  run_simulation();
  return 0;
}
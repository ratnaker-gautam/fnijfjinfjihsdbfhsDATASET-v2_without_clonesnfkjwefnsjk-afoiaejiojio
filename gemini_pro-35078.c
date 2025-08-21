//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

// Elevator data structure
typedef struct Elevator {
  int current_floor;
  int direction; // 1 for up, -1 for down, 0 for idle
  int passengers[NUM_FLOORS]; // 1 if passenger wants to go to that floor
} Elevator;

// Initialize the simulation
void init(Elevator elevators[]) {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].current_floor = 0;
    elevators[i].direction = 0;
    for (int j = 0; j < NUM_FLOORS; j++) {
      elevators[i].passengers[j] = 0;
    }
  }
}

// Simulate one time step
void update(Elevator elevators[]) {
  // Move elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    if (elevators[i].direction == 1) {
      elevators[i].current_floor++;
    } else if (elevators[i].direction == -1) {
      elevators[i].current_floor--;
    }
  }

  // Handle passenger requests
  for (int i = 0; i < NUM_FLOORS; i++) {
    // Check if any passengers want to get on at this floor
    if (rand() % 10 == 0) {
      int dest_floor = rand() % NUM_FLOORS;
      if (dest_floor != i) {
        // Find an elevator going in the right direction
        int best_elevator = -1;
        for (int j = 0; j < NUM_ELEVATORS; j++) {
          if (elevators[j].passengers[dest_floor] == 1 && elevators[j].direction == 1 && (best_elevator == -1 || elevators[j].current_floor < elevators[best_elevator].current_floor)) {
            best_elevator = j;
          } else if (elevators[j].passengers[dest_floor] == 1 && elevators[j].direction == -1 && (best_elevator == -1 || elevators[j].current_floor > elevators[best_elevator].current_floor)) {
            best_elevator = j;
          }
        }

        // If an elevator was found, add the passenger
        if (best_elevator != -1) {
          elevators[best_elevator].passengers[i] = 1;
        }
      }
    }

    // Check if any passengers want to get off at this floor
    for (int j = 0; j < NUM_ELEVATORS; j++) {
      if (elevators[j].passengers[i] == 1) {
        elevators[j].passengers[i] = 0;
      }
    }
  }

  // Update elevator directions
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    // If the elevator is idle, check if there are any passengers waiting
    if (elevators[i].direction == 0) {
      int best_floor = -1;
      for (int j = 0; j < NUM_FLOORS; j++) {
        if (elevators[i].passengers[j] == 1) {
          if (best_floor == -1 || abs(elevators[i].current_floor - j) < abs(elevators[i].current_floor - best_floor)) {
            best_floor = j;
          }
        }
      }

      // If a passenger was found, set the elevator's direction
      if (best_floor != -1) {
        if (best_floor < elevators[i].current_floor) {
          elevators[i].direction = -1;
        } else if (best_floor > elevators[i].current_floor) {
          elevators[i].direction = 1;
        }
      }
    }
  }
}

// Print the current state of the simulation
void print_state(Elevator elevators[]) {
  printf("Current state of the simulation:\n\n");
  for (int i = 0; i < NUM_FLOORS; i++) {
    printf("%d: ", i);
    for (int j = 0; j < NUM_ELEVATORS; j++) {
      if (elevators[j].current_floor == i) {
        printf(" E-%d", j + 1);
      }
    }
    printf("\n");
  }
  printf("\n");
}

int main() {
  // Initialize the elevators
  Elevator elevators[NUM_ELEVATORS];
  init(elevators);

  // Simulate the elevator system
  for (int i = 0; i < 100; i++) {
    update(elevators);
    print_state(elevators);
  }

  return 0;
}
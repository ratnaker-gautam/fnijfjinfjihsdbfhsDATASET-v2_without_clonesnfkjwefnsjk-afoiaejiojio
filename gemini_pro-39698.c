//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 5

typedef struct passenger {
  int floor;
  int destination;
} passenger;

typedef struct elevator {
  int current_floor;
  int direction;  // 1 for up, -1 for down, 0 for idle
  passenger passengers[MAX_PASSENGERS];
  int num_passengers;
} elevator;

// Initialize the elevators
void init_elevators(elevator *elevators) {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].current_floor = 0;
    elevators[i].direction = 0;
    elevators[i].num_passengers = 0;
  }
}

// Initialize the passengers
void init_passengers(passenger *passengers) {
  srand(time(NULL));
  for (int i = 0; i < 100; i++) {
    passengers[i].floor = rand() % NUM_FLOORS;
    passengers[i].destination = rand() % NUM_FLOORS;
  }
}

// Move the elevators
void move_elevators(elevator *elevators) {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    if (elevators[i].direction == 1) {
      elevators[i].current_floor++;
    } else if (elevators[i].direction == -1) {
      elevators[i].current_floor--;
    }
  }
}

// Check for passengers waiting at the current floor
void check_for_passengers(elevator *elevators, passenger *passengers) {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    for (int j = 0; j < 100; j++) {
      if (passengers[j].floor == elevators[i].current_floor && passengers[j].destination != -1) {
        if (elevators[i].num_passengers < MAX_PASSENGERS) {
          elevators[i].passengers[elevators[i].num_passengers] = passengers[j];
          elevators[i].num_passengers++;
          passengers[j].destination = -1;  // Mark the passenger as picked up
        }
      }
    }
  }
}

// Check for passengers to drop off at the current floor
void drop_off_passengers(elevator *elevators) {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    for (int j = 0; j < elevators[i].num_passengers; j++) {
      if (elevators[i].passengers[j].destination == elevators[i].current_floor) {
        elevators[i].passengers[j] = elevators[i].passengers[elevators[i].num_passengers - 1];
        elevators[i].num_passengers--;
      }
    }
  }
}

// Print the status of the elevators
void print_elevators(elevator *elevators) {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    printf("Elevator %d: ", i + 1);
    if (elevators[i].direction == 1) {
      printf("Up, ");
    } else if (elevators[i].direction == -1) {
      printf("Down, ");
    } else {
      printf("Idle, ");
    }
    printf("Current floor: %d, ", elevators[i].current_floor);
    printf("Passengers: ");
    for (int j = 0; j < elevators[i].num_passengers; j++) {
      printf("%d, ", elevators[i].passengers[j].destination);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the elevators and passengers
  elevator elevators[NUM_ELEVATORS];
  passenger passengers[100];
  init_elevators(elevators);
  init_passengers(passengers);

  // Run the simulation for 1000 steps
  for (int i = 0; i < 1000; i++) {
    // Move the elevators
    move_elevators(elevators);

    // Check for passengers waiting at the current floor
    check_for_passengers(elevators, passengers);

    // Check for passengers to drop off at the current floor
    drop_off_passengers(elevators);

    // Print the status of the elevators
    print_elevators(elevators);
  }

  return 0;
}
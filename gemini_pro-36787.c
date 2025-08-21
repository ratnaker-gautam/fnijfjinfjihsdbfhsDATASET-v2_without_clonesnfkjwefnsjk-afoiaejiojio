//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator states
#define IDLE 0
#define GOING_UP 1
#define GOING_DOWN 2

// Elevator directions
#define UP 1
#define DOWN -1

// Building constants
#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

// Elevator structure
typedef struct {
  int state;
  int direction;
  int current_floor;
  int destination_floor;
  int passengers[NUM_FLOORS];
} Elevator;

// Building structure
typedef struct {
  int floors[NUM_FLOORS];
  Elevator elevators[NUM_ELEVATORS];
} Building;

// Initialize the building
void init_building(Building *building) {
  for (int i = 0; i < NUM_FLOORS; i++) {
    building->floors[i] = 0;
  }

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    Elevator *elevator = &building->elevators[i];

    elevator->state = IDLE;
    elevator->direction = UP;
    elevator->current_floor = 0;
    elevator->destination_floor = -1;

    for (int j = 0; j < NUM_FLOORS; j++) {
      elevator->passengers[j] = 0;
    }
  }
}

// Request an elevator from a floor
void request_elevator(Building *building, int floor) {
  // Find the closest elevator that is going in the desired direction
  Elevator *closest_elevator = NULL;
  int closest_distance = NUM_FLOORS + 1;

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    Elevator *elevator = &building->elevators[i];

    // Check if the elevator is idle or going in the desired direction
    if (elevator->state == IDLE || elevator->direction == UP && floor > elevator->current_floor || elevator->direction == DOWN && floor < elevator->current_floor) {
      // Calculate the distance between the elevator and the floor
      int distance = abs(elevator->current_floor - floor);

      // Check if the elevator is closer than the current closest elevator
      if (distance < closest_distance) {
        closest_elevator = elevator;
        closest_distance = distance;
      }
    }
  }

  // If a closest elevator was found, add the passenger to the elevator's list of passengers
  if (closest_elevator) {
    closest_elevator->passengers[floor] = 1;
  }
}

// Update the elevators
void update_elevators(Building *building) {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    Elevator *elevator = &building->elevators[i];

    // Check if the elevator is idle
    if (elevator->state == IDLE) {
      // Check if there is a passenger waiting on any floor
      for (int j = 0; j < NUM_FLOORS; j++) {
        if (building->floors[j]) {
          // Request an elevator from the floor
          request_elevator(building, j);
        }
      }
    } else {
      // Check if the elevator has reached its destination floor
      if (elevator->current_floor == elevator->destination_floor) {
        // Unload the passengers at the destination floor
        for (int j = 0; j < NUM_FLOORS; j++) {
          if (elevator->passengers[j]) {
            building->floors[j] = 0;
            elevator->passengers[j] = 0;
          }
        }

        // If there are no more passengers, set the elevator to idle
        if (elevator->destination_floor == -1) {
          elevator->state = IDLE;
        }
      } else {
        // Move the elevator in the direction of its destination floor
        elevator->current_floor += elevator->direction;
      }
    }
  }
}

// Print the building state
void print_building(Building *building) {
  // Print the floors
  for (int i = NUM_FLOORS - 1; i >= 0; i--) {
    printf("%d: ", i);

    for (int j = 0; j < NUM_FLOORS; j++) {
      if (building->floors[j]) {
        printf("P ");
      } else {
        printf(". ");
      }
    }

    printf("\n");
  }

  // Print the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    Elevator *elevator = &building->elevators[i];

    printf("Elevator %d: ", i);

    switch (elevator->state) {
      case IDLE:
        printf("Idle");
        break;
      case GOING_UP:
        printf("Going up");
        break;
      case GOING_DOWN:
        printf("Going down");
        break;
    }

    if (elevator->destination_floor != -1) {
      printf(" to floor %d", elevator->destination_floor);
    }

    printf("\n");
  }

  printf("\n");
}

// Main function
int main() {
  // Initialize the building
  Building building;
  init_building(&building);

  // Request an elevator from the 5th floor
  request_elevator(&building, 5);

  // Update the elevators
  update_elevators(&building);

  // Print the building state
  print_building(&building);

  return 0;
}
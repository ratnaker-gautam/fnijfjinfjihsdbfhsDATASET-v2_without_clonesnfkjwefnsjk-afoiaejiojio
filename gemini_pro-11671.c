//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOORS 10
#define CAPACITY 5

// Elevator data structure
typedef struct Elevator {
  int floor;
  int direction;
  int passengers;
  int target_floors[FLOORS];
} Elevator;

// Initialize elevator
void init_elevator(Elevator *elevator) {
  elevator->floor = 0;
  elevator->direction = 1;
  elevator->passengers = 0;
  for (int i = 0; i < FLOORS; i++) {
    elevator->target_floors[i] = 0;
  }
}

// Request elevator
void request_elevator(Elevator *elevator, int floor) {
  elevator->target_floors[floor] = 1;
}

// Move elevator
void move_elevator(Elevator *elevator) {
  // Check if there are any target floors
  int target_floor = -1;
  for (int i = 0; i < FLOORS; i++) {
    if (elevator->target_floors[i]) {
      target_floor = i;
      break;
    }
  }

  // If there are no target floors, stop the elevator
  if (target_floor == -1) {
    elevator->direction = 0;
    return;
  }

  // Move elevator towards the target floor
  if (elevator->floor < target_floor) {
    elevator->floor++;
  } else if (elevator->floor > target_floor) {
    elevator->floor--;
  }

  // Unload passengers at the target floor
  if (elevator->floor == target_floor) {
    elevator->passengers--;
    elevator->target_floors[target_floor] = 0;
  }
}

// Print elevator status
void print_elevator(Elevator *elevator) {
  printf("Floor: %d\n", elevator->floor);
  printf("Direction: %d\n", elevator->direction);
  printf("Passengers: %d\n", elevator->passengers);
  printf("Target floors: ");
  for (int i = 0; i < FLOORS; i++) {
    printf("%d ", elevator->target_floors[i]);
  }
  printf("\n");
}

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create elevator
  Elevator elevator;
  init_elevator(&elevator);

  // Request elevator at random floors
  for (int i = 0; i < 1000; i++) {
    request_elevator(&elevator, rand() % FLOORS);
  }

  // Move elevator
  while (elevator.direction) {
    move_elevator(&elevator);
    print_elevator(&elevator);
  }

  return 0;
}
//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_FLOOR 1
#define MAX_FLOOR 10

#define ELEVATOR_MOVING 1
#define ELEVATOR_STOPPED 0

typedef struct {
  int current_floor;
  int destination_floor;
  int status;
} Elevator;

void move_elevator(Elevator *elevator) {
  if (elevator->current_floor == elevator->destination_floor) {
    elevator->status = ELEVATOR_STOPPED;
  } else if (elevator->current_floor < elevator->destination_floor) {
    elevator->current_floor++;
  } else {
    elevator->current_floor--;
  }
}

int main() {
  Elevator elevator;

  srand(time(NULL));

  elevator.current_floor = MIN_FLOOR;
  elevator.destination_floor = MIN_FLOOR;
  elevator.status = ELEVATOR_STOPPED;

  while (1) {
    // Generate a new destination floor
    elevator.destination_floor = rand() % (MAX_FLOOR - MIN_FLOOR + 1) + MIN_FLOOR;

    // Move the elevator
    while (elevator.status == ELEVATOR_MOVING) {
      move_elevator(&elevator);
    }

    // Print the elevator's status
    printf("Elevator is on floor %d.\n", elevator.current_floor);
  }

  return 0;
}
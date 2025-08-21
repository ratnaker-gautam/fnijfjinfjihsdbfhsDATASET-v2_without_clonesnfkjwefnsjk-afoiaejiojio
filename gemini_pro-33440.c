//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: decentralized
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// State of an elevator
typedef enum {
  IDLE,
  UP,
  DOWN,
} ElevatorState;

// Elevator structure
typedef struct {
  int current_floor;
  ElevatorState state;
  bool up_requests[10];
  bool down_requests[10];
} Elevator;

// Initializes an elevator
void init_elevator(Elevator *elevator) {
  elevator->current_floor = 0;
  elevator->state = IDLE;
  for (int i = 0; i < 10; i++) {
    elevator->up_requests[i] = false;
    elevator->down_requests[i] = false;
  }
}

// Moves the elevator up one floor
void move_up(Elevator *elevator) {
  elevator->current_floor++;
}

// Moves the elevator down one floor
void move_down(Elevator *elevator) {
  elevator->current_floor--;
}

// Handles a request to go up from a given floor
void handle_up_request(Elevator *elevator, int floor) {
  elevator->up_requests[floor] = true;
  if (elevator->state == IDLE) {
    elevator->state = UP;
  }
}

// Handles a request to go down from a given floor
void handle_down_request(Elevator *elevator, int floor) {
  elevator->down_requests[floor] = true;
  if (elevator->state == IDLE) {
    elevator->state = DOWN;
  }
}

// Simulates the elevator moving
void simulate_elevator(Elevator *elevator) {
  while (true) {
    switch (elevator->state) {
      case IDLE:
        // Check if there are any requests to handle
        for (int i = 0; i < 10; i++) {
          if (elevator->up_requests[i]) {
            elevator->state = UP;
            break;
          } else if (elevator->down_requests[i]) {
            elevator->state = DOWN;
            break;
          }
        }

        // If there are no requests, stay idle
        if (elevator->state == IDLE) {
          sleep(1);
          continue;
        }

        // Otherwise, start moving in the requested direction
        if (elevator->state == UP) {
          move_up(elevator);
        } else {
          move_down(elevator);
        }
        break;

      case UP:
        // Check if the elevator has reached the highest floor with a request
        bool reached_highest_floor = true;
        for (int i = elevator->current_floor + 1; i < 10; i++) {
          if (elevator->up_requests[i]) {
            reached_highest_floor = false;
            break;
          }
        }

        // If the elevator has reached the highest floor, stop moving
        if (reached_highest_floor) {
          elevator->state = IDLE;
          continue;
        }

        // Otherwise, keep moving up
        move_up(elevator);
        break;

      case DOWN:
        // Check if the elevator has reached the lowest floor with a request
        bool reached_lowest_floor = true;
        for (int i = elevator->current_floor - 1; i >= 0; i--) {
          if (elevator->down_requests[i]) {
            reached_lowest_floor = false;
            break;
          }
        }

        // If the elevator has reached the lowest floor, stop moving
        if (reached_lowest_floor) {
          elevator->state = IDLE;
          continue;
        }

        // Otherwise, keep moving down
        move_down(elevator);
        break;
    }

    // Print the elevator's state
    printf("Elevator: %d, State: %d\n", elevator->current_floor, elevator->state);
  }
}

int main() {
  // Create an elevator
  Elevator elevator;
  init_elevator(&elevator);

  // Handle some requests
  handle_up_request(&elevator, 3);
  handle_down_request(&elevator, 7);
  handle_up_request(&elevator, 5);
  handle_down_request(&elevator, 1);

  // Simulate the elevator
  simulate_elevator(&elevator);

  return 0;
}
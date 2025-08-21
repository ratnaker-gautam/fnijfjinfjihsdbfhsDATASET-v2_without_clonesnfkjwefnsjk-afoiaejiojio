//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: puzzling
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define FLOORS 10
#define ELEVATORS 3
#define MIN_FLOOR 1
#define MAX_FLOOR 10

typedef struct {
  int32_t floor;
  bool up;
  bool down;
  int32_t num_passengers;
} elevator_t;

typedef struct {
  int32_t floor;
  bool up;
  bool down;
} request_t;

elevator_t elevators[ELEVATORS];
request_t requests[FLOORS * 2];

void init_elevators() {
  for (int i = 0; i < ELEVATORS; i++) {
    elevators[i].floor = MIN_FLOOR;
    elevators[i].up = false;
    elevators[i].down = false;
    elevators[i].num_passengers = 0;
  }
}

void init_requests() {
  for (int i = 0; i < FLOORS * 2; i++) {
    requests[i].floor = 0;
    requests[i].up = false;
    requests[i].down = false;
  }
}

void process_requests() {
  for (int i = 0; i < FLOORS * 2; i++) {
    if (requests[i].floor != 0) {
      // Find the closest elevator
      int32_t closest_elevator = -1;
      int32_t closest_distance = 10000;
      for (int j = 0; j < ELEVATORS; j++) {
        int32_t distance = abs(elevators[j].floor - requests[i].floor);
        if (distance < closest_distance) {
          closest_elevator = j;
          closest_distance = distance;
        }
      }

      // Update the elevator's direction
      if (requests[i].up) {
        elevators[closest_elevator].up = true;
      } else {
        elevators[closest_elevator].down = true;
      }

      // Update the elevator's destination
      elevators[closest_elevator].floor = requests[i].floor;

      // Clear the request
      requests[i].floor = 0;
      requests[i].up = false;
      requests[i].down = false;
    }
  }
}

void update_elevators() {
  for (int i = 0; i < ELEVATORS; i++) {
    // Move the elevator
    if (elevators[i].up) {
      elevators[i].floor++;
    } else if (elevators[i].down) {
      elevators[i].floor--;
    }

    // Check if the elevator has reached its destination
    if (elevators[i].floor == MIN_FLOOR) {
      elevators[i].up = false;
    } else if (elevators[i].floor == MAX_FLOOR) {
      elevators[i].down = false;
    }
  }
}

int main() {
  init_elevators();
  init_requests();

  while (true) {
    process_requests();
    update_elevators();
  }

  return 0;
}
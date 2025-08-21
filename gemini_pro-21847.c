//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 5

typedef struct {
  int floor;
  int direction;
  int num_passengers;
} Elevator;

typedef struct {
  int floor;
  int direction;
} Request;

int main() {
  // Initialize the elevators
  Elevator elevators[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = 1;
    elevators[i].num_passengers = 0;
  }

  // Initialize the requests
  Request requests[NUM_FLOORS];
  for (int i = 0; i < NUM_FLOORS; i++) {
    requests[i].floor = i;
    requests[i].direction = 1;
  }

  // Main simulation loop
  while (1) {
    // Check for new requests
    for (int i = 0; i < NUM_FLOORS; i++) {
      if (requests[i].direction != 0) {
        // Find the closest elevator that can service the request
        int closest_elevator = -1;
        int min_distance = NUM_FLOORS;
        for (int j = 0; j < NUM_ELEVATORS; j++) {
          int distance = abs(elevators[j].floor - requests[i].floor);
          if (distance < min_distance && elevators[j].direction == requests[i].direction) {
            closest_elevator = j;
            min_distance = distance;
          }
        }

        // If a suitable elevator is found, add the request to its queue
        if (closest_elevator != -1) {
          elevators[closest_elevator].num_passengers++;
          requests[i].direction = 0;
        }
      }
    }

    // Move the elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
      if (elevators[i].num_passengers > 0) {
        // If the elevator is full, move it to the next floor
        if (elevators[i].num_passengers == MAX_PASSENGERS) {
          elevators[i].floor += elevators[i].direction;
        }
        // Otherwise, move the elevator towards the next request
        else {
          int next_request = -1;
          int min_distance = NUM_FLOORS;
          for (int j = 0; j < NUM_FLOORS; j++) {
            if (requests[j].direction != 0 && requests[j].floor >= elevators[i].floor && requests[j].floor <= elevators[i].floor + elevators[i].direction) {
              int distance = abs(elevators[i].floor - requests[j].floor);
              if (distance < min_distance) {
                next_request = j;
                min_distance = distance;
              }
            }
          }

          if (next_request != -1) {
            elevators[i].floor += elevators[i].direction;
          }
        }
      }
      // If the elevator is empty, move it to the next floor in its direction
      else {
        elevators[i].floor += elevators[i].direction;
      }

      // Wrap around the floors
      if (elevators[i].floor == NUM_FLOORS) {
        elevators[i].floor = 0;
      }
      else if (elevators[i].floor == -1) {
        elevators[i].floor = NUM_FLOORS - 1;
      }
    }

    // Print the elevator status
    for (int i = 0; i < NUM_ELEVATORS; i++) {
      printf("Elevator %d: floor %d, direction %d, passengers %d\n", i, elevators[i].floor, elevators[i].direction, elevators[i].num_passengers);
    }

    // Sleep for a bit
    sleep(1);
  }

  return 0;
}
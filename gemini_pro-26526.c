//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOORS 10
#define ELEVATORS 3

typedef struct {
  int floor;
  int direction;
} Request;

typedef struct {
  int floor;
  int requests[FLOORS];
} Elevator;

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create elevators
  Elevator elevators[ELEVATORS];
  for (int i = 0; i < ELEVATORS; i++) {
    elevators[i].floor = 0;
    for (int j = 0; j < FLOORS; j++) {
      elevators[i].requests[j] = 0;
    }
  }

  // Generate random requests
  Request requests[10];
  for (int i = 0; i < 10; i++) {
    requests[i].floor = rand() % FLOORS;
    requests[i].direction = rand() % 2;
  }

  // Simulate elevator movement
  while (1) {
    // Check for requests at each floor
    for (int i = 0; i < FLOORS; i++) {
      if (requests[i].floor == i) {
        // Find the closest elevator
        int closestElevator = -1;
        int closestDistance = FLOORS;
        for (int j = 0; j < ELEVATORS; j++) {
          int distance = abs(elevators[j].floor - i);
          if (distance < closestDistance) {
            closestDistance = distance;
            closestElevator = j;
          }
        }

        // Add the request to the closest elevator
        elevators[closestElevator].requests[i] = 1;
      }
    }

    // Move elevators
    for (int i = 0; i < ELEVATORS; i++) {
      // Find the next floor to move to
      int nextFloor = -1;
      int minDistance = FLOORS;
      for (int j = 0; j < FLOORS; j++) {
        if (elevators[i].requests[j] == 1) {
          int distance = abs(elevators[i].floor - j);
          if (distance < minDistance) {
            minDistance = distance;
            nextFloor = j;
          }
        }
      }

      // Move the elevator to the next floor
      if (nextFloor != -1) {
        elevators[i].floor = nextFloor;
        elevators[i].requests[nextFloor] = 0;
      }
    }

    // Print the elevator status
    for (int i = 0; i < ELEVATORS; i++) {
      printf("Elevator %d: floor %d, requests: ", i, elevators[i].floor);
      for (int j = 0; j < FLOORS; j++) {
        printf("%d ", elevators[i].requests[j]);
      }
      printf("\n");
    }
  }

  return 0;
}
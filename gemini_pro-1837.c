//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define FLOORS 10
#define ELEVATORS 2

int main() {
  // Initialize the elevator system
  int floors[FLOORS];
  int elevators[ELEVATORS];
  for (int i = 0; i < FLOORS; i++) {
    floors[i] = 0;
  }
  for (int i = 0; i < ELEVATORS; i++) {
    elevators[i] = 0;
  }

  // Start the elevator system
  while (1) {
    // Check for new requests
    for (int i = 0; i < FLOORS; i++) {
      if (floors[i] != 0) {
        // Find the closest elevator to the requested floor
        int closest_elevator = -1;
        int closest_distance = -1;
        for (int j = 0; j < ELEVATORS; j++) {
          if (abs(elevators[j] - i) < closest_distance || closest_distance == -1) {
            closest_elevator = j;
            closest_distance = abs(elevators[j] - i);
          }
        }

        // Send the closest elevator to the requested floor
        elevators[closest_elevator] = i;
        floors[i] = 0;
      }
    }

    // Move the elevators
    for (int i = 0; i < ELEVATORS; i++) {
      if (elevators[i] != 0) {
        if (elevators[i] < FLOORS) {
          elevators[i]++;
        } else {
          elevators[i]--;
        }
      }
    }

    // Print the elevator system
    printf("Elevator System:\n");
    for (int i = 0; i < FLOORS; i++) {
      if (floors[i] != 0) {
        printf("Floor %d: %d people waiting\n", i, floors[i]);
      }
    }
    for (int i = 0; i < ELEVATORS; i++) {
      printf("Elevator %d: at floor %d\n", i, elevators[i]);
    }
    printf("\n");

    // Sleep for a bit
    sleep(1);
  }

  return 0;
}
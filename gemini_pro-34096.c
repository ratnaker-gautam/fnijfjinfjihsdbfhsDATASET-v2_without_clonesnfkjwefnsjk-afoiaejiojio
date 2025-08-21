//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 5
#define MAX_PASSENGERS 10

typedef struct {
  int floor;
  int destination;
  int passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].destination = 0;
    elevators[i].passengers = 0;
  }
}

void print_elevators() {
  printf("Current elevator status:\n");
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    printf("Elevator %d: floor %d, destination %d, passengers %d\n", i, elevators[i].floor, elevators[i].destination, elevators[i].passengers);
  }
}

int main() {
  srand(time(NULL));

  initialize_elevators();

  while (1) {
    // Simulate passengers entering the elevators
    for (int i = 0; i < NUM_FLOORS; i++) {
      int num_passengers = rand() % MAX_PASSENGERS;
      for (int j = 0; j < num_passengers; j++) {
        // Find an elevator that is going to the passenger's destination floor
        int elevator_index = -1;
        for (int k = 0; k < NUM_ELEVATORS; k++) {
          if (elevators[k].destination == i) {
            elevator_index = k;
            break;
          }
        }

        // If no elevator is going to the passenger's destination floor, find the closest elevator
        if (elevator_index == -1) {
          int closest_elevator_index = -1;
          int closest_distance = NUM_FLOORS;
          for (int k = 0; k < NUM_ELEVATORS; k++) {
            int distance = abs(elevators[k].floor - i);
            if (distance < closest_distance) {
              closest_elevator_index = k;
              closest_distance = distance;
            }
          }

          elevator_index = closest_elevator_index;
        }

        // Add the passenger to the elevator
        elevators[elevator_index].passengers++;
      }
    }

    // Simulate elevators moving
    for (int i = 0; i < NUM_ELEVATORS; i++) {
      if (elevators[i].floor == elevators[i].destination) {
        // The elevator has reached its destination, so unload the passengers
        elevators[i].passengers = 0;

        // If there are no more passengers waiting on the elevator's current floor, send the elevator back to the first floor
        if (elevators[i].floor == 0) {
          elevators[i].destination = NUM_FLOORS - 1;
        } else {
          elevators[i].destination = 0;
        }
      } else {
        // The elevator is not at its destination, so move it closer to its destination
        if (elevators[i].floor < elevators[i].destination) {
          elevators[i].floor++;
        } else {
          elevators[i].floor--;
        }
      }
    }

    // Print the current elevator status
    print_elevators();
  }

  return 0;
}
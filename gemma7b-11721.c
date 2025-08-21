//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 5
#define MAX_PASSENGERS 10

typedef struct Passenger {
  char name[20];
  int floor;
  struct Passenger* next;
} Passenger;

void simulate_elevator(Passenger* passengers) {
  int current_floor = 1;
  int destination_floor;

  printf("Current floor: %d\n", current_floor);

  while (passengers) {
    destination_floor = passengers->floor;

    if (current_floor != destination_floor) {
      current_floor++;

      if (current_floor == destination_floor) {
        printf("Passenger: %s arrived on floor %d\n", passengers->name, current_floor);
        passengers = passengers->next;
      } else {
        printf("Elevator moving to floor %d...\n", current_floor);
      }
    } else {
      printf("Passenger: %s arrived on floor %d\n", passengers->name, current_floor);
      passengers = passengers->next;
    }
  }

  printf("Elevator at floor %d\n", current_floor);
}

int main() {
  Passenger* passengers = NULL;
  int num_passengers = 0;

  // Create passengers
  for (int i = 0; i < num_passengers; i++) {
    passengers = (Passenger*)malloc(sizeof(Passenger));
    passengers->name[0] = 'A' + i;
    passengers->floor = rand() % NUM_FLOORS + 1;
    passengers->next = NULL;

    if (passengers) {
      passengers->next = passengers;
    }
  }

  // Simulate elevator
  simulate_elevator(passengers);

  return 0;
}
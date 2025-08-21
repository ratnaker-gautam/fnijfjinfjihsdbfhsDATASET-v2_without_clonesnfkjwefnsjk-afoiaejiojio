//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: Ken Thompson
// Elevator Simulation in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MAX_FLOORS 10
#define MAX_PASSENGERS 10

// Define structs
typedef struct {
  int current_floor;
  int destination_floor;
} Elevator;

typedef struct {
  int current_floor;
  int destination_floor;
} Passenger;

// Define functions
void print_elevator(Elevator e) {
  printf("Elevator: %d -> %d\n", e.current_floor, e.destination_floor);
}

void print_passenger(Passenger p) {
  printf("Passenger: %d -> %d\n", p.current_floor, p.destination_floor);
}

void move_elevator(Elevator *e) {
  int direction = e->destination_floor - e->current_floor;
  if (direction > 0) {
    e->current_floor += 1;
  } else if (direction < 0) {
    e->current_floor -= 1;
  }
}

void move_passenger(Passenger *p) {
  int direction = p->destination_floor - p->current_floor;
  if (direction > 0) {
    p->current_floor += 1;
  } else if (direction < 0) {
    p->current_floor -= 1;
  }
}

int main() {
  // Initialize variables
  srand(time(NULL));
  Elevator elevator = {0, 0};
  Passenger passengers[MAX_PASSENGERS];
  int num_passengers = 0;

  // Main loop
  while (1) {
    // Generate a random number of passengers
    num_passengers = rand() % MAX_PASSENGERS + 1;

    // Generate passengers
    for (int i = 0; i < num_passengers; i++) {
      passengers[i].current_floor = rand() % MAX_FLOORS;
      passengers[i].destination_floor = rand() % MAX_FLOORS;
    }

    // Move elevator
    move_elevator(&elevator);

    // Move passengers
    for (int i = 0; i < num_passengers; i++) {
      move_passenger(&passengers[i]);
    }

    // Print status
    print_elevator(elevator);
    for (int i = 0; i < num_passengers; i++) {
      print_passenger(passengers[i]);
    }
  }

  return 0;
}
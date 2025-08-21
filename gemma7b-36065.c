//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: high level of detail
#include <stdlib.h>
#include <stdio.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct Passenger {
  char name[20];
  int floor;
  int destination;
} Passenger;

void simulate_elevator(Passenger passengers[]) {
  int current_floor = 1;
  int num_passengers = 0;

  // Loop until all passengers have reached their destinations
  while (num_passengers < MAX_PASSENGERS) {
    // Check if the current floor is the destination for any passenger
    for (int i = 0; i < MAX_PASSENGERS; i++) {
      if (passengers[i].floor == current_floor) {
        // Passenger reaches their destination, remove them from the elevator
        num_passengers--;
        printf("%s has reached floor %d.\n", passengers[i].name, current_floor);
      }
    }

    // Move the elevator to the next floor
    current_floor++;

    // If the elevator reaches the top floor, start from the bottom
    if (current_floor > MAX_FLOORS) {
      current_floor = 1;
    }
  }

  // All passengers have reached their destinations
  printf("The elevator is now at floor %d.\n", current_floor);
}

int main() {
  Passenger passengers[MAX_PASSENGERS] = {
    {"John Doe", 3, 5},
    {"Jane Doe", 5, 2},
    {"Peter Pan", 2, 4},
    {"Mary Poppins", 4, 3},
    {"The Cat in the Hat", 1, 4}
  };

  simulate_elevator(passengers);

  return 0;
}
//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

struct elevator {
  int current_floor;
  int direction;
  int capacity;
  int passengers[MAX_CAPACITY];
};

int main() {
  struct elevator elev;
  int i, j;
  char input;

  // Initialize elevator
  elev.current_floor = 1;
  elev.direction = 1;
  elev.capacity = 0;
  for (i = 0; i < MAX_CAPACITY; i++) {
    elev.passengers[i] = 0;
  }

  while (1) {
    // Display current floor and capacity
    printf("Current floor: %d\n", elev.current_floor);
    printf("Capacity: %d\n", elev.capacity);

    // Ask for input
    printf("Enter a command (F)orward, (B)ackward, (I)n, (O)ut, or (Q)uit: ");
    input = getchar();

    // Process input
    switch (input) {
      case 'F':
        elev.current_floor += elev.direction;
        break;
      case 'B':
        elev.current_floor -= elev.direction;
        break;
      case 'I':
        if (elev.capacity < MAX_CAPACITY) {
          elev.capacity++;
        }
        break;
      case 'O':
        if (elev.capacity > 0) {
          elev.capacity--;
        }
        break;
      case 'Q':
        return 0;
    }

    // Check if elevator is on a floor
    if (elev.current_floor == 1 || elev.current_floor == MAX_FLOORS) {
      elev.direction *= -1;
    }

    // Check if elevator is at a floor with passengers
    for (i = 0; i < MAX_CAPACITY; i++) {
      if (elev.passengers[i] == elev.current_floor) {
        elev.capacity++;
      }
    }

    // Check if elevator is full
    if (elev.capacity == MAX_CAPACITY) {
      printf("Elevator is full.\n");
      elev.capacity = 0;
    }

    // Check if elevator is empty
    if (elev.capacity == 0) {
      printf("Elevator is empty.\n");
    }

    // Wait for next iteration
    sleep(1);
  }

  return 0;
}
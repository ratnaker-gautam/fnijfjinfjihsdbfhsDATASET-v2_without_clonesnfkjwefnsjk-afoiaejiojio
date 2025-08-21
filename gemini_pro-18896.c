//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
  int floor;
  int direction;
  int num_passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void init_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = 1;
    elevators[i].num_passengers = 0;
  }
}

void move_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    if (elevators[i].direction == 1) {
      elevators[i].floor++;
      if (elevators[i].floor == NUM_FLOORS - 1) {
        elevators[i].direction = -1;
      }
    } else {
      elevators[i].floor--;
      if (elevators[i].floor == 0) {
        elevators[i].direction = 1;
      }
    }
  }
}

void print_elevators() {
  printf("Elevator Status:\n");
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    printf("Elevator %d: Floor %d, Direction %d, Passengers %d\n", i, elevators[i].floor, elevators[i].direction, elevators[i].num_passengers);
  }
}

int main() {
  srand(time(NULL));

  init_elevators();

  for (int i = 0; i < 100; i++) {
    move_elevators();
    print_elevators();
  }

  return 0;
}
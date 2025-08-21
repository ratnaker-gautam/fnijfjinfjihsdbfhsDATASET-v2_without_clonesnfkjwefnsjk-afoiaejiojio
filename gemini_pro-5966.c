//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: paranoid
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
  int floor;
  int direction;
  int num_people;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void init_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = 1;
    elevators[i].num_people = 0;
  }
}

int get_random_floor() {
  return rand() % NUM_FLOORS;
}

void move_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    if (elevators[i].floor == 0) {
      elevators[i].direction = 1;
    } else if (elevators[i].floor == NUM_FLOORS - 1) {
      elevators[i].direction = -1;
    }
    elevators[i].floor += elevators[i].direction;
  }
}

void print_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    printf("Elevator %d: floor %d, direction %d, num_people %d\n", i, elevators[i].floor, elevators[i].direction, elevators[i].num_people);
  }
}

int main() {
  srand(time(NULL));

  init_elevators();

  while (1) {
    move_elevators();

    print_elevators();

    sleep(1);
  }

  return 0;
}
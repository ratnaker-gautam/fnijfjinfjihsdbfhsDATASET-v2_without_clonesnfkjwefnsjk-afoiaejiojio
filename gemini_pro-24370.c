//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOORS 10
#define ELEVATORS 3
#define PASSENGERS 100

typedef struct {
  int floor;
  int destination;
  int time_entered;
} Passenger;

typedef struct {
  int floor;
  int direction;
  Passenger* passengers[PASSENGERS];
  int num_passengers;
} Elevator;

Elevator elevators[ELEVATORS];
Passenger passengers[PASSENGERS];

void init_elevators() {
  for (int i = 0; i < ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = 1;
    elevators[i].num_passengers = 0;
  }
}

void init_passengers() {
  srand(time(NULL));
  for (int i = 0; i < PASSENGERS; i++) {
    passengers[i].floor = rand() % FLOORS;
    passengers[i].destination = rand() % FLOORS;
    passengers[i].time_entered = rand() % 10;
  }
}

void move_elevators() {
  for (int i = 0; i < ELEVATORS; i++) {
    if (elevators[i].direction == 1) {
      elevators[i].floor++;
      if (elevators[i].floor == FLOORS) {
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

void load_passengers() {
  for (int i = 0; i < PASSENGERS; i++) {
    if (passengers[i].time_entered == 0) {
      for (int j = 0; j < ELEVATORS; j++) {
        if (elevators[j].floor == passengers[i].floor
            && elevators[j].direction == 1) {
          elevators[j].passengers[elevators[j].num_passengers] = &passengers[i];
          elevators[j].num_passengers++;
          passengers[i].time_entered = -1;
          break;
        }
      }
    }
  }
}

void unload_passengers() {
  for (int i = 0; i < ELEVATORS; i++) {
    for (int j = 0; j < elevators[i].num_passengers; j++) {
      if (elevators[i].floor == elevators[i].passengers[j]->destination) {
        elevators[i].passengers[j] = NULL;
        elevators[i].num_passengers--;
      }
    }
  }
}

void print_elevators() {
  for (int i = 0; i < ELEVATORS; i++) {
    printf("Elevator %d: ", i);
    for (int j = 0; j < elevators[i].num_passengers; j++) {
      printf("%d ", elevators[i].passengers[j]->destination);
    }
    printf("\n");
  }
}

int main() {
  init_elevators();
  init_passengers();

  int time = 0;
  while (time < 100) {
    move_elevators();
    load_passengers();
    unload_passengers();
    print_elevators();
    time++;
  }

  return 0;
}
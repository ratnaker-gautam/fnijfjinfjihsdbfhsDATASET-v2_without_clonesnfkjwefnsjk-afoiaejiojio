//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: paranoid
#include <assert.h>
#include <stdbool.h>
#include <stdint-gcc.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

typedef enum {
  UP,
  DOWN,
  IDLE
} direction_t;

typedef struct {
  uint8_t floor;
  direction_t direction;
  bool in_transit;
} elevator_state_t;

typedef struct {
  bool up[MAX_FLOORS];
  bool down[MAX_FLOORS];
} floor_waiting_t;

elevator_state_t elevators[MAX_ELEVATORS];
floor_waiting_t floor_waiting;

void init_simulation() {
  for (uint8_t i = 0; i < MAX_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = IDLE;
    elevators[i].in_transit = false;
  }
  for (uint8_t i = 0; i < MAX_FLOORS; i++) {
    floor_waiting.up[i] = false;
    floor_waiting.down[i] = false;
  }
}

void process_event(uint8_t floor, direction_t direction) {
  if (direction == UP) {
    floor_waiting.up[floor] = true;
  } else if (direction == DOWN) {
    floor_waiting.down[floor] = true;
  }
}

void update_elevators() {
  for (uint8_t i = 0; i < MAX_ELEVATORS; i++) {
    if (elevators[i].in_transit) {
      if (elevators[i].direction == UP) {
        if (elevators[i].floor == MAX_FLOORS - 1 || !floor_waiting.up[elevators[i].floor + 1]) {
          elevators[i].direction = DOWN;
        } else {
          elevators[i].floor++;
        }
      } else if (elevators[i].direction == DOWN) {
        if (elevators[i].floor == 0 || !floor_waiting.down[elevators[i].floor - 1]) {
          elevators[i].direction = UP;
        } else {
          elevators[i].floor--;
        }
      }
    } else {
      if (floor_waiting.up[elevators[i].floor] || floor_waiting.down[elevators[i].floor]) {
        elevators[i].in_transit = true;
        if (floor_waiting.up[elevators[i].floor]) {
          elevators[i].direction = UP;
        } else {
          elevators[i].direction = DOWN;
        }
      }
    }
  }
}

void print_elevator_status() {
  printf("Elevator Status:\n");
  for (uint8_t i = 0; i < MAX_ELEVATORS; i++) {
    printf("Elevator %d: Floor %d, Direction %s, In Transit %s\n",
           i,
           elevators[i].floor,
           elevators[i].direction == UP ? "UP" : elevators[i].direction == DOWN ? "DOWN" : "IDLE",
           elevators[i].in_transit ? "Yes" : "No");
  }
}

void print_floor_waiting() {
  printf("Floor Waiting:\n");
  for (uint8_t i = 0; i < MAX_FLOORS; i++) {
    printf("Floor %d: Up %s, Down %s\n",
           i,
           floor_waiting.up[i] ? "Yes" : "No",
           floor_waiting.down[i] ? "Yes" : "No");
  }
}

int main() {
  init_simulation();
  while (true) {
    process_event(0, UP);
    process_event(3, DOWN);
    process_event(7, UP);
    process_event(2, DOWN);
    update_elevators();
    print_elevator_status();
    print_floor_waiting();
  }
  return 0;
}
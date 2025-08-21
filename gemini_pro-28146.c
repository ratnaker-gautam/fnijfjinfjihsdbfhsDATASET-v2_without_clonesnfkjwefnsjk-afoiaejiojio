//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Elevator states
#define ELEVATOR_IDLE 0
#define ELEVATOR_UP 1
#define ELEVATOR_DOWN 2
#define ELEVATOR_BROKEN 3

// Floor states
#define FLOOR_WAITING 0
#define FLOOR_REQUESTED_UP 1
#define FLOOR_REQUESTED_DOWN 2

// Global variables
int elevator_state = ELEVATOR_IDLE;
int elevator_floor = 0;
int floor_states[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int num_passengers = 0;
int max_passengers = 10;
int time_to_next_event = 0;

// Function prototypes
void initialize();
void update();
void handle_event();
void print_state();
int get_random_number(int min, int max);

int main() {
  initialize();

  while (1) {
    update();
    handle_event();
    print_state();
    usleep(time_to_next_event * 100000);
  }

  return 0;
}

void initialize() {
  srand(time(NULL));
  time_to_next_event = get_random_number(1, 10);
}

void update() {
  // Update elevator state
  switch (elevator_state) {
    case ELEVATOR_IDLE:
      if (floor_states[elevator_floor] != FLOOR_WAITING) {
        if (floor_states[elevator_floor] == FLOOR_REQUESTED_UP) {
          elevator_state = ELEVATOR_UP;
        } else if (floor_states[elevator_floor] == FLOOR_REQUESTED_DOWN) {
          elevator_state = ELEVATOR_DOWN;
        }
      }
      break;
    case ELEVATOR_UP:
      if (elevator_floor < 9) {
        elevator_floor++;
      } else {
        elevator_state = ELEVATOR_DOWN;
      }
      break;
    case ELEVATOR_DOWN:
      if (elevator_floor > 0) {
        elevator_floor--;
      } else {
        elevator_state = ELEVATOR_UP;
      }
      break;
    case ELEVATOR_BROKEN:
      break;
  }

  // Update floor states
  for (int i = 0; i < 10; i++) {
    if (floor_states[i] == FLOOR_WAITING) {
      if (rand() % 100 < 10) {
        floor_states[i] = FLOOR_REQUESTED_UP;
      } else if (rand() % 100 < 10) {
        floor_states[i] = FLOOR_REQUESTED_DOWN;
      }
    }
  }

  // Update time to next event
  time_to_next_event = get_random_number(1, 10);
}

void handle_event() {
  // Handle elevator events
  switch (elevator_state) {
    case ELEVATOR_IDLE:
      if (floor_states[elevator_floor] != FLOOR_WAITING) {
        if (floor_states[elevator_floor] == FLOOR_REQUESTED_UP) {
          elevator_state = ELEVATOR_UP;
          floor_states[elevator_floor] = FLOOR_WAITING;
        } else if (floor_states[elevator_floor] == FLOOR_REQUESTED_DOWN) {
          elevator_state = ELEVATOR_DOWN;
          floor_states[elevator_floor] = FLOOR_WAITING;
        }
      }
      break;
    case ELEVATOR_UP:
      if (elevator_floor < 9) {
        if (floor_states[elevator_floor + 1] == FLOOR_REQUESTED_UP) {
          floor_states[elevator_floor + 1] = FLOOR_WAITING;
        } else if (floor_states[elevator_floor + 1] == FLOOR_REQUESTED_DOWN) {
          elevator_state = ELEVATOR_DOWN;
          floor_states[elevator_floor] = FLOOR_WAITING;
        }
      } else {
        elevator_state = ELEVATOR_DOWN;
        floor_states[elevator_floor] = FLOOR_WAITING;
      }
      break;
    case ELEVATOR_DOWN:
      if (elevator_floor > 0) {
        if (floor_states[elevator_floor - 1] == FLOOR_REQUESTED_DOWN) {
          floor_states[elevator_floor - 1] = FLOOR_WAITING;
        } else if (floor_states[elevator_floor - 1] == FLOOR_REQUESTED_UP) {
          elevator_state = ELEVATOR_UP;
          floor_states[elevator_floor] = FLOOR_WAITING;
        }
      } else {
        elevator_state = ELEVATOR_UP;
        floor_states[elevator_floor] = FLOOR_WAITING;
      }
      break;
    case ELEVATOR_BROKEN:
      break;
  }

  // Handle floor events
  for (int i = 0; i < 10; i++) {
    if (floor_states[i] == FLOOR_WAITING) {
      if (rand() % 100 < 10) {
        floor_states[i] = FLOOR_REQUESTED_UP;
      } else if (rand() % 100 < 10) {
        floor_states[i] = FLOOR_REQUESTED_DOWN;
      }
    }
  }
}

void print_state() {
  printf("Elevator state: ");
  switch (elevator_state) {
    case ELEVATOR_IDLE:
      printf("Idle");
      break;
    case ELEVATOR_UP:
      printf("Up");
      break;
    case ELEVATOR_DOWN:
      printf("Down");
      break;
    case ELEVATOR_BROKEN:
      printf("Broken");
      break;
  }
  printf("\n");

  printf("Elevator floor: %d\n", elevator_floor);

  printf("Floor states:\n");
  for (int i = 0; i < 10; i++) {
    printf("Floor %d: ", i);
    switch (floor_states[i]) {
      case FLOOR_WAITING:
        printf("Waiting");
        break;
      case FLOOR_REQUESTED_UP:
        printf("Requested up");
        break;
      case FLOOR_REQUESTED_DOWN:
        printf("Requested down");
        break;
    }
    printf("\n");
  }

  printf("\n");
}

int get_random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}
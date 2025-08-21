//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUILDING_FLOORS 10
#define ELEVATOR_CAPACITY 5

// Elevator states
#define IDLE 0
#define MOVING_UP 1
#define MOVING_DOWN 2

// Person states
#define WAITING 0
#define IN_ELEVATOR 1
#define EXITING 2

// Elevator struct
typedef struct Elevator {
  int state;
  int current_floor;
  int destination_floor;
  int num_passengers;
  int passengers[ELEVATOR_CAPACITY];
} Elevator;

// Person struct
typedef struct Person {
  int state;
  int current_floor;
  int destination_floor;
} Person;

// Building struct
typedef struct Building {
  Elevator elevator;
  Person people[BUILDING_FLOORS];
} Building;

// Initialize the building
void init_building(Building *building) {
  // Initialize elevator
  building->elevator.state = IDLE;
  building->elevator.current_floor = 1;
  building->elevator.destination_floor = 0;
  building->elevator.num_passengers = 0;
  for (int i = 0; i < ELEVATOR_CAPACITY; i++) {
    building->elevator.passengers[i] = -1;
  }

  // Initialize people
  for (int i = 0; i < BUILDING_FLOORS; i++) {
    building->people[i].state = WAITING;
    building->people[i].current_floor = i + 1;
    building->people[i].destination_floor = 0;
  }
}

// Randomly generate a destination floor for a person
int get_random_destination_floor(int current_floor) {
  int destination_floor;
  do {
    destination_floor = rand() % BUILDING_FLOORS + 1;
  } while (destination_floor == current_floor);
  return destination_floor;
}

// Update the elevator's state
void update_elevator_state(Building *building) {
  Elevator *elevator = &building->elevator;

  // If elevator is idle, check for people waiting
  if (elevator->state == IDLE) {
    for (int i = 0; i < BUILDING_FLOORS; i++) {
      Person *person = &building->people[i];
      if (person->state == WAITING && person->current_floor == elevator->current_floor) {
        // Person enters elevator
        person->state = IN_ELEVATOR;
        elevator->passengers[elevator->num_passengers] = i;
        elevator->num_passengers++;
        elevator->destination_floor = person->destination_floor;
        elevator->state = MOVING_UP;
        break;
      }
    }
  }

  // If elevator is moving up, check if it has reached its destination floor
  else if (elevator->state == MOVING_UP) {
    if (elevator->current_floor == elevator->destination_floor) {
      // Elevator has reached its destination floor
      elevator->state = IDLE;

      // People exit elevator
      for (int i = 0; i < elevator->num_passengers; i++) {
        int person_index = elevator->passengers[i];
        Person *person = &building->people[person_index];
        person->state = EXITING;
        elevator->passengers[i] = -1;
        elevator->num_passengers--;
      }
    } else {
      // Elevator continues moving up
      elevator->current_floor++;
    }
  }

  // If elevator is moving down, check if it has reached the ground floor
  else if (elevator->state == MOVING_DOWN) {
    if (elevator->current_floor == 1) {
      // Elevator has reached the ground floor
      elevator->state = IDLE;

      // People exit elevator
      for (int i = 0; i < elevator->num_passengers; i++) {
        int person_index = elevator->passengers[i];
        Person *person = &building->people[person_index];
        person->state = EXITING;
        elevator->passengers[i] = -1;
        elevator->num_passengers--;
      }
    } else {
      // Elevator continues moving down
      elevator->current_floor--;
    }
  }
}

// Update the people's states
void update_people_states(Building *building) {
  for (int i = 0; i < BUILDING_FLOORS; i++) {
    Person *person = &building->people[i];

    // If person is waiting, randomly generate a destination floor
    if (person->state == WAITING) {
      person->destination_floor = get_random_destination_floor(person->current_floor);
    }

    // If person is exiting, reset their state and destination floor
    else if (person->state == EXITING) {
      person->state = WAITING;
      person->destination_floor = 0;
    }
  }
}

// Print the current state of the building
void print_building_state(Building *building) {
  Elevator *elevator = &building->elevator;

  printf("\nCurrent floor: %d\n", elevator->current_floor);

  // Print elevator passengers
  printf("Elevator passengers: ");
  for (int i = 0; i < elevator->num_passengers; i++) {
    int person_index = elevator->passengers[i];
    Person *person = &building->people[person_index];
    printf("%d ", person->current_floor);
  }
  printf("\n");

  // Print people waiting on each floor
  for (int i = 0; i < BUILDING_FLOORS; i++) {
    Person *person = &building->people[i];
    if (person->state == WAITING) {
      printf("Floor %d: %d waiting\n", person->current_floor, person->destination_floor);
    }
  }
}

int main() {
  srand(time(NULL));

  Building building;
  init_building(&building);

  for (int i = 0; i < 100; i++) {
    update_elevator_state(&building);
    update_people_states(&building);
    print_building_state(&building);
  }

  return 0;
}
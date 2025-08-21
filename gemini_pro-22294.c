//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator states
#define IDLE 0
#define UP 1
#define DOWN 2

// Passenger states
#define WAITING 0
#define IN_ELEVATOR 1

// Building parameters
#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS_PER_ELEVATOR 4

// Elevator data structure
typedef struct {
  int state;
  int current_floor;
  int destination_floor;
  int num_passengers;
  int passengers[MAX_PASSENGERS_PER_ELEVATOR];
} Elevator;

// Passenger data structure
typedef struct {
  int state;
  int current_floor;
  int destination_floor;
} Passenger;

// Building data structure
typedef struct {
  Elevator elevators[NUM_ELEVATORS];
  Passenger passengers[NUM_FLOORS * 2]; // Double the number of passengers to account for those waiting and those in the elevator
} Building;

// Function to initialize the building
void init_building(Building *building) {
  // Initialize the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    building->elevators[i].state = IDLE;
    building->elevators[i].current_floor = 0;
    building->elevators[i].destination_floor = -1;
    building->elevators[i].num_passengers = 0;
  }

  // Initialize the passengers
  for (int i = 0; i < NUM_FLOORS * 2; i++) {
    building->passengers[i].state = WAITING;
    building->passengers[i].current_floor = rand() % NUM_FLOORS;
    building->passengers[i].destination_floor = rand() % NUM_FLOORS;
  }
}

// Function to print the current state of the building
void print_building(Building *building) {
  // Print the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    printf("Elevator %d: ", i);
    switch (building->elevators[i].state) {
      case IDLE:
        printf("Idle\n");
        break;
      case UP:
        printf("Going up to floor %d\n", building->elevators[i].destination_floor);
        break;
      case DOWN:
        printf("Going down to floor %d\n", building->elevators[i].destination_floor);
        break;
    }
  }

  // Print the passengers
  for (int i = 0; i < NUM_FLOORS * 2; i++) {
    printf("Passenger %d: ", i);
    switch (building->passengers[i].state) {
      case WAITING:
        printf("Waiting on floor %d for elevator to go to floor %d\n", building->passengers[i].current_floor, building->passengers[i].destination_floor);
        break;
      case IN_ELEVATOR:
        printf("In elevator %d, going to floor %d\n", building->passengers[i].current_floor, building->passengers[i].destination_floor);
        break;
    }
  }
}

// Function to update the state of the building
void update_building(Building *building) {
  // Update the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    Elevator *elevator = &building->elevators[i];

    // If the elevator is idle, check if there are any passengers waiting on the current floor
    if (elevator->state == IDLE) {
      for (int j = 0; j < NUM_FLOORS * 2; j++) {
        Passenger *passenger = &building->passengers[j];

        // If there is a passenger waiting on the current floor and their destination floor is not the current floor, add them to the elevator
        if (passenger->state == WAITING && passenger->current_floor == elevator->current_floor && passenger->destination_floor != elevator->current_floor) {
          elevator->passengers[elevator->num_passengers++] = passenger;
          passenger->state = IN_ELEVATOR;
          passenger->current_floor = elevator->current_floor;
        }
      }

      // If there are no passengers waiting on the current floor, check if there are any passengers in the elevator who want to get off on the current floor
      if (elevator->num_passengers == 0) {
        for (int j = 0; j < elevator->num_passengers; j++) {
          Passenger *passenger = &elevator->passengers[j];

          // If a passenger wants to get off on the current floor, remove them from the elevator
          if (passenger->destination_floor == elevator->current_floor) {
            for (int k = j + 1; k < elevator->num_passengers; k++) {
              elevator->passengers[k - 1] = elevator->passengers[k];
            }
            elevator->num_passengers--;
            passenger->state = WAITING;
            passenger->current_floor = elevator->current_floor;
          }
        }
      }

      // If the elevator is not idle, move it towards its destination floor
      if (elevator->state != IDLE) {
        if (elevator->current_floor < elevator->destination_floor) {
          elevator->current_floor++;
        } else if (elevator->current_floor > elevator->destination_floor) {
          elevator->current_floor--;
        }
      }
    }
  }

  // Update the passengers
  for (int i = 0; i < NUM_FLOORS * 2; i++) {
    Passenger *passenger = &building->passengers[i];

    // If the passenger is in the elevator, check if they have reached their destination floor
    if (passenger->state == IN_ELEVATOR) {
      if (passenger->destination_floor == passenger->current_floor) {
        passenger->state = WAITING;
        passenger->current_floor = passenger->destination_floor;
      }
    }
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the building
  Building building;
  init_building(&building);

  // Print the initial state of the building
  print_building(&building);

  // Update the state of the building 10 times
  for (int i = 0; i < 10; i++) {
    update_building(&building);

    // Print the updated state of the building
    print_building(&building);
  }

  return 0;
}
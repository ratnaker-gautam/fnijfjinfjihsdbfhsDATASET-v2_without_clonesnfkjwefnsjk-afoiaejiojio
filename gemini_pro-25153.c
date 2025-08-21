//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

// Elevator states
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING 1
#define ELEVATOR_DOOR_OPEN 2

// Elevator directions
#define ELEVATOR_UP 1
#define ELEVATOR_DOWN -1

// Person states
#define PERSON_WAITING 0
#define PERSON_IN_ELEVATOR 1
#define PERSON_ARRIVED 2

// Data structures

typedef struct {
  int floor;
  int direction;
  int state;
} Elevator;

typedef struct {
  int floor;
  int destination;
  int state;
} Person;

// Global variables

Elevator elevators[NUM_ELEVATORS];
Person people[100];
int num_people = 0;

// Function prototypes

void initialize_simulation();
void update_simulation();
void print_simulation();

// Main function

int main() {
  // Initialize the simulation
  initialize_simulation();

  // Update the simulation until all people have arrived at their destinations
  while (num_people > 0) {
    update_simulation();
  }

  // Print the final state of the simulation
  print_simulation();

  return 0;
}

// Function definitions

void initialize_simulation() {
  // Initialize the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = ELEVATOR_UP;
    elevators[i].state = ELEVATOR_IDLE;
  }

  // Initialize the people
  for (int i = 0; i < num_people; i++) {
    people[i].floor = rand() % NUM_FLOORS;
    people[i].destination = rand() % NUM_FLOORS;
    people[i].state = PERSON_WAITING;
  }
}

void update_simulation() {
  // Update the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    switch (elevators[i].state) {
      case ELEVATOR_IDLE:
        // Check if there are any people waiting on the elevator's floor
        for (int j = 0; j < num_people; j++) {
          if (people[j].state == PERSON_WAITING && people[j].floor == elevators[i].floor) {
            // Add the person to the elevator
            people[j].state = PERSON_IN_ELEVATOR;
            elevators[i].state = ELEVATOR_MOVING;

            // Update the elevator's direction
            if (people[j].destination > elevators[i].floor) {
              elevators[i].direction = ELEVATOR_UP;
            } else {
              elevators[i].direction = ELEVATOR_DOWN;
            }

            break;
          }
        }

        break;

      case ELEVATOR_MOVING:
        // Move the elevator one floor in the direction it is traveling
        elevators[i].floor += elevators[i].direction;

        // Check if the elevator has reached the destination floor of any of the people in the elevator
        for (int j = 0; j < num_people; j++) {
          if (people[j].state == PERSON_IN_ELEVATOR && people[j].destination == elevators[i].floor) {
            // Remove the person from the elevator
            people[j].state = PERSON_ARRIVED;
            num_people--;

            // Update the elevator's direction
            if (elevators[i].direction == ELEVATOR_UP) {
              elevators[i].direction = ELEVATOR_DOWN;
            } else {
              elevators[i].direction = ELEVATOR_UP;
            }

            break;
          }
        }

        break;

      case ELEVATOR_DOOR_OPEN:
        // Open the elevator doors
        elevators[i].state = ELEVATOR_IDLE;

        break;
    }
  }
}

void print_simulation() {
  // Print the state of the simulation
  printf("Elevators:\n");
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    printf("  Elevator %d: floor %d, direction %d, state %d\n", i, elevators[i].floor, elevators[i].direction, elevators[i].state);
  }

  printf("\nPeople:\n");
  for (int i = 0; i < num_people; i++) {
    printf("  Person %d: floor %d, destination %d, state %d\n", i, people[i].floor, people[i].destination, people[i].state);
  }
}
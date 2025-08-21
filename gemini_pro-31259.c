//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: peaceful
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <assert.h>

// Define the elevator's states
#define IDLE 0
#define MOVING_UP 1
#define MOVING_DOWN 2
#define DOOR_OPEN 3

// Define the elevator's capacity
#define CAPACITY 4

// Define the number of floors
#define FLOORS 10

// Create a struct to represent the elevator
typedef struct {
  int state;
  int current_floor;
  int destination_floor;
  int passengers[CAPACITY];
} Elevator;

// Create a function to initialize the elevator
void elevator_init(Elevator *elevator) {
  elevator->state = IDLE;
  elevator->current_floor = 0;
  elevator->destination_floor = 0;
  for (int i = 0; i < CAPACITY; i++) {
    elevator->passengers[i] = -1;
  }
}

// Create a function to add a passenger to the elevator
void elevator_add_passenger(Elevator *elevator, int passenger) {
  // Check if the elevator is full
  if (elevator->state == IDLE && elevator->current_floor == 0) {
    // Add the passenger to the elevator
    for (int i = 0; i < CAPACITY; i++) {
      if (elevator->passengers[i] == -1) {
        elevator->passengers[i] = passenger;
        break;
      }
    }
    // Set the elevator's destination floor
    elevator->destination_floor = passenger;
    // Set the elevator's state to MOVING_UP
    elevator->state = MOVING_UP;
  } else {
    // The elevator is not available, so the passenger must wait
    printf("The elevator is not available. Please wait.\n");
  }
}

// Create a function to remove a passenger from the elevator
void elevator_remove_passenger(Elevator *elevator, int passenger) {
  // Check if the passenger is in the elevator
  for (int i = 0; i < CAPACITY; i++) {
    if (elevator->passengers[i] == passenger) {
      // Remove the passenger from the elevator
      elevator->passengers[i] = -1;
      break;
    }
  }
  // Check if the elevator is empty
  if (elevator->state == IDLE && elevator->current_floor == 0) {
    // Set the elevator's state to IDLE
    elevator->state = IDLE;
  } else if (elevator->state == MOVING_UP && elevator->current_floor < elevator->destination_floor) {
    // Set the elevator's state to MOVING_UP
    elevator->state = MOVING_UP;
  } else if (elevator->state == MOVING_DOWN && elevator->current_floor > elevator->destination_floor) {
    // Set the elevator's state to MOVING_DOWN
    elevator->state = MOVING_DOWN;
  }
}

// Create a function to simulate the elevator's movement
void elevator_move(Elevator *elevator) {
  // Check if the elevator is moving
  if (elevator->state == MOVING_UP || elevator->state == MOVING_DOWN) {
    // Increment or decrement the elevator's current floor
    if (elevator->state == MOVING_UP) {
      elevator->current_floor++;
    } else if (elevator->state == MOVING_DOWN) {
      elevator->current_floor--;
    }
    // Check if the elevator has reached its destination floor
    if (elevator->current_floor == elevator->destination_floor) {
      // Set the elevator's state to DOOR_OPEN
      elevator->state = DOOR_OPEN;
      // Open the elevator's doors
      printf("The elevator doors are now open.\n");
      // Allow passengers to enter and exit the elevator
      for (int i = 0; i < CAPACITY; i++) {
        if (elevator->passengers[i] != -1) {
          // Remove the passenger from the elevator
          elevator_remove_passenger(elevator, elevator->passengers[i]);
          // Print a message indicating that the passenger has exited the elevator
          printf("Passenger %d has exited the elevator.\n", elevator->passengers[i]);
        }
      }
      // Close the elevator's doors
      printf("The elevator doors are now closed.\n");
      // Set the elevator's state to IDLE
      elevator->state = IDLE;
    }
  }
}

// Create a function to print the elevator's status
void elevator_print_status(Elevator *elevator) {
  // Print the elevator's state
  printf("The elevator is currently %s.\n", elevator->state == IDLE ? "idle" : elevator->state == MOVING_UP ? "moving up" : elevator->state == MOVING_DOWN ? "moving down" : "door open");
  // Print the elevator's current floor
  printf("The elevator is currently on floor %d.\n", elevator->current_floor);
  // Print the elevator's destination floor
  printf("The elevator is currently going to floor %d.\n", elevator->destination_floor);
  // Print the elevator's passengers
  printf("The elevator currently has %d passengers: ", elevator->passengers[0] == -1 ? 0 : 1);
  for (int i = 1; i < CAPACITY; i++) {
    if (elevator->passengers[i] != -1) {
      printf("%d, ", elevator->passengers[i]);
    }
  }
  printf("\n");
}

// Create a main function
int main() {
  // Create an elevator
  Elevator elevator;
  
  // Initialize the elevator
  elevator_init(&elevator);
  
  // Add passengers to the elevator
  elevator_add_passenger(&elevator, 1);
  elevator_add_passenger(&elevator, 2);
  elevator_add_passenger(&elevator, 3);
  
  // Print the elevator's status
  elevator_print_status(&elevator);
  
  // Move the elevator
  while (elevator.state != IDLE) {
    elevator_move(&elevator);
    // Sleep for 1 second
    sleep(1);
    // Print the elevator's status
    elevator_print_status(&elevator);
  }
  
  return 0;
}
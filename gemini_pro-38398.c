//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: detailed
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

// Elevator states
#define IDLE 0
#define UP 1
#define DOWN 2

// Building parameters
#define NUM_FLOORS 10  // Number of floors in the building
#define FLOOR_HEIGHT 300 // Height of each floor in centimeters

// Elevator parameters
#define ELEVATOR_SPEED 30 // Speed of the elevator in centimeters per second
#define ELEVATOR_CAPACITY 10 // Capacity of the elevator in passengers

// Passenger parameters
#define NUM_PASSENGERS 20  // Number of passengers in the building
#define MAX_WAIT_TIME 180  // Maximum amount of time a passenger will wait for an elevator in seconds

// Global variables
int elevator_state = IDLE;  // Current state of the elevator
int elevator_position = 0;  // Current position of the elevator in centimeters
int elevator_passengers = 0;  // Number of passengers currently in the elevator
int passenger_requests[NUM_FLOORS];  // Array of passenger requests for each floor
int passenger_destinations[NUM_PASSENGERS];  // Array of destination floors for each passenger
int passenger_wait_times[NUM_PASSENGERS];  // Array of wait times for each passenger

// Function to initialize the elevator simulation
void init_elevator() {
  elevator_state = IDLE;
  elevator_position = 0;
  elevator_passengers = 0;
  for (int i = 0; i < NUM_FLOORS; i++) {
    passenger_requests[i] = 0;
  }
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    passenger_destinations[i] = rand() % NUM_FLOORS;
    passenger_wait_times[i] = 0;
  }
}

// Function to simulate the elevator's movement
void move_elevator() {
  switch (elevator_state) {
    case IDLE:
      // Check for passenger requests
      for (int i = 0; i < NUM_FLOORS; i++) {
        if (passenger_requests[i] > 0) {
          elevator_state = UP;
          elevator_position = i * FLOOR_HEIGHT;
          break;
        }
      }
      for (int i = NUM_FLOORS - 1; i >= 0; i--) {
        if (passenger_requests[i] < 0) {
          elevator_state = DOWN;
          elevator_position = i * FLOOR_HEIGHT;
          break;
        }
      }
      break;
    case UP:
      // Move the elevator up one floor
      elevator_position += ELEVATOR_SPEED;
      if (elevator_position >= NUM_FLOORS * FLOOR_HEIGHT) {
        elevator_state = IDLE;
        elevator_position = NUM_FLOORS * FLOOR_HEIGHT;
      }
      break;
    case DOWN:
      // Move the elevator down one floor
      elevator_position -= ELEVATOR_SPEED;
      if (elevator_position <= 0) {
        elevator_state = IDLE;
        elevator_position = 0;
      }
      break;
  }
}

// Function to simulate the passengers' behavior
void update_passengers() {
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    // Check if the passenger is waiting for the elevator
    if (passenger_wait_times[i] > MAX_WAIT_TIME) {
      // The passenger has waited too long and will leave the building
      passenger_requests[passenger_destinations[i]]--;
      passenger_wait_times[i] = 0;
    } else {
      // The passenger is still waiting for the elevator
      passenger_wait_times[i]++;
    }
  }
}

// Function to print the current state of the elevator simulation
void print_elevator() {
  printf("Elevator state: ");
  switch (elevator_state) {
    case IDLE:
      printf("IDLE\n");
      break;
    case UP:
      printf("UP\n");
      break;
    case DOWN:
      printf("DOWN\n");
      break;
  }
  printf("Elevator position: %d cm\n", elevator_position);
  printf("Elevator passengers: %d\n", elevator_passengers);
  printf("Passenger requests:\n");
  for (int i = 0; i < NUM_FLOORS; i++) {
    printf("  Floor %d: %d\n", i, passenger_requests[i]);
  }
  printf("Passenger destinations:\n");
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    printf("  Passenger %d: %d\n", i, passenger_destinations[i]);
  }
  printf("Passenger wait times:\n");
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    printf("  Passenger %d: %d\n", i, passenger_wait_times[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Initialize the elevator simulation
  init_elevator();

  // Simulate the elevator's movement and passengers' behavior for 10 seconds
  for (int i = 0; i < 10; i++) {
    move_elevator();
    update_passengers();
    print_elevator();
    sleep(1);
  }

  return 0;
}
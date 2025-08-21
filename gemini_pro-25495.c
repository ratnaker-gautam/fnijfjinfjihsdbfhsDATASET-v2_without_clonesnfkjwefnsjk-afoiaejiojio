//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rooms in the house
#define NUM_ROOMS 5

// Define the possible states of a room
#define OFF 0
#define ON 1

// Define the possible actions that can be taken
#define TURN_ON 1
#define TURN_OFF 0

// Define the probability of each action being taken
#define P_TURN_ON 0.2
#define P_TURN_OFF 0.8

// Define the initial state of each room
int room_states[NUM_ROOMS] = {OFF, OFF, OFF, OFF, OFF};

// Function to print the current state of the house
void print_house_state() {
  printf("Current state of the house:\n");
  for (int i = 0; i < NUM_ROOMS; i++) {
    printf("Room %d: %s\n", i + 1, room_states[i] == ON ? "ON" : "OFF");
  }
}

// Function to take an action in a room
void take_action(int room, int action) {
  if (action == TURN_ON) {
    room_states[room] = ON;
  } else if (action == TURN_OFF) {
    room_states[room] = OFF;
  }
}

// Function to simulate the smart home automation system
void simulate_smart_home() {
  // Seed the random number generator
  srand(time(NULL));

  // Loop forever
  while (1) {
    // Print the current state of the house
    print_house_state();

    // For each room in the house
    for (int i = 0; i < NUM_ROOMS; i++) {
      // Generate a random number to determine the action to take
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the probability of turning on the room, turn it on
      if (r < P_TURN_ON) {
        take_action(i, TURN_ON);
      }
      // Otherwise, if the random number is less than the probability of turning off the room, turn it off
      else if (r < P_TURN_OFF) {
        take_action(i, TURN_OFF);
      }
    }

    // Sleep for a random amount of time
    sleep(rand() % 10);
  }
}

// Main function
int main() {
  // Simulate the smart home automation system
  simulate_smart_home();

  return 0;
}
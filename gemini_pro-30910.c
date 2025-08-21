//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_TIME 1000000 // Maximum time in seconds
#define MIN_TIME -1000000 // Minimum time in seconds
#define MAX_STEPS 100 // Maximum number of steps

// Global variables
int current_time = 0; // Current time in seconds
int steps_taken = 0; // Number of steps taken

// Function to simulate time travel
void time_travel(int steps) {
  // Check if the number of steps is valid
  if (steps < 0 || steps > MAX_STEPS) {
    printf("Invalid number of steps: %d\n", steps);
    return;
  }

  // Update the current time
  current_time += steps;

  // Check if the current time is valid
  if (current_time < MIN_TIME || current_time > MAX_TIME) {
    printf("Invalid time: %d\n", current_time);
    return;
  }

  // Update the number of steps taken
  steps_taken += steps;
}

// Function to print the current time
void print_time() {
  // Convert the current time to a human-readable format
  time_t t = current_time;
  struct tm *tm = localtime(&t);
  char buf[100];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);

  // Print the current time
  printf("Current time: %s\n", buf);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number of steps
  int steps = rand() % (MAX_STEPS + 1);

  // Simulate time travel
  time_travel(steps);

  // Print the current time
  print_time();

  // Print the number of steps taken
  printf("Steps taken: %d\n", steps_taken);

  return 0;
}
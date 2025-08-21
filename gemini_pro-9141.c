//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps per day
#define MAX_STEPS 10000

// Define the minimum number of steps per day
#define MIN_STEPS 5000

// Define the target number of steps per day
#define TARGET_STEPS 7500

// Define the number of days to track steps
#define NUM_DAYS 7

// Define the array to store the steps taken each day
int steps[NUM_DAYS];

// Define the function to get the current time
time_t get_time() {
  time_t t;
  time(&t);
  return t;
}

// Define the function to get the steps taken today
int get_today_steps() {
  // Get the current time
  time_t t = get_time();

  // Get the number of seconds since midnight
  int seconds = t % 86400;

  // Calculate the number of steps taken per second
  int steps_per_second = (MAX_STEPS - MIN_STEPS) / 86400;

  // Calculate the number of steps taken today
  int steps_today = steps_per_second * seconds;

  // Return the number of steps taken today
  return steps_today;
}

// Define the function to print the steps taken each day
void print_steps() {
  // Print the header
  printf("Steps Taken Each Day\n");
  printf("--------------------\n");

  // Print the steps taken each day
  for (int i = 0; i < NUM_DAYS; i++) {
    printf("Day %d: %d steps\n", i + 1, steps[i]);
  }

  // Print the total number of steps taken
  int total_steps = 0;
  for (int i = 0; i < NUM_DAYS; i++) {
    total_steps += steps[i];
  }
  printf("Total steps: %d\n", total_steps);
}

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Get the steps taken each day
  for (int i = 0; i < NUM_DAYS; i++) {
    steps[i] = rand() % (MAX_STEPS - MIN_STEPS + 1) + MIN_STEPS;
  }

  // Print the steps taken each day
  print_steps();

  // Check if the target number of steps was reached
  int target_reached = 0;
  for (int i = 0; i < NUM_DAYS; i++) {
    if (steps[i] >= TARGET_STEPS) {
      target_reached = 1;
      break;
    }
  }

  // Print a message based on whether the target number of steps was reached
  if (target_reached) {
    printf("Congratulations! You reached your target number of steps.\n");
  } else {
    printf("Keep up the good work! You're almost there.\n");
  }

  return 0;
}
//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of steps a user can take in a day
#define MAX_STEPS 10000

// Define the number of steps taken by the user today
int steps_taken = 0;

// Define the time of the last step taken
time_t last_step_time = 0;

// Function to track a step
void track_step() {
  // Increment the number of steps taken today
  steps_taken++;

  // Update the time of the last step taken
  last_step_time = time(NULL);
}

// Function to display the number of steps taken today
void display_steps() {
  printf("Number of steps taken today: %d\n", steps_taken);
}

// Function to calculate the percentage of steps completed
double calculate_percentage(int steps_completed) {
  int total_steps = MAX_STEPS;
  double percentage = (double)steps_completed / total_steps * 100;
  return percentage;
}

// Function to display the percentage of steps completed
void display_percentage(double percentage) {
  printf("Percentage of steps completed: %.2f%\n", percentage);
}

int main() {
  // Track a step
  track_step();

  // Track a step
  track_step();

  // Display the number of steps taken today
  display_steps();

  // Calculate the percentage of steps completed
  int steps_completed = steps_taken;
  double percentage = calculate_percentage(steps_completed);

  // Display the percentage of steps completed
  display_percentage(percentage);

  return 0;
}
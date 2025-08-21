//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps per day
#define MAX_STEPS_PER_DAY 10000

// Define the target number of steps per day
#define TARGET_STEPS_PER_DAY 8000

// Define the number of days to track
#define NUM_DAYS_TO_TRACK 7

// Define the colors for the fitness tracker display
#define COLOR_GREEN "\033[0;32m"
#define COLOR_YELLOW "\033[0;33m"
#define COLOR_RED "\033[0;31m"
#define COLOR_RESET "\033[0m"

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array to store the number of steps taken each day
  int steps_taken[NUM_DAYS_TO_TRACK];

  // Generate random steps for each day
  for (int i = 0; i < NUM_DAYS_TO_TRACK; i++) {
    steps_taken[i] = rand() % MAX_STEPS_PER_DAY;
  }

  // Create a fitness tracker display
  printf("\n");
  printf("Fitness Tracker\n");
  printf("--------------------\n");

  // Display the number of steps taken each day
  for (int i = 0; i < NUM_DAYS_TO_TRACK; i++) {
    printf("Day %d: ", i + 1);

    // Color the steps taken based on whether they meet the target
    if (steps_taken[i] >= TARGET_STEPS_PER_DAY) {
      printf(COLOR_GREEN "%d\n" COLOR_RESET, steps_taken[i]);
    } else if (steps_taken[i] >= TARGET_STEPS_PER_DAY * 0.8) {
      printf(COLOR_YELLOW "%d\n" COLOR_RESET, steps_taken[i]);
    } else {
      printf(COLOR_RED "%d\n" COLOR_RESET, steps_taken[i]);
    }
  }

  // Calculate the average number of steps taken per day
  int total_steps = 0;
  for (int i = 0; i < NUM_DAYS_TO_TRACK; i++) {
    total_steps += steps_taken[i];
  }
  float average_steps = (float)total_steps / NUM_DAYS_TO_TRACK;

  // Display the average number of steps taken per day
  printf("\n");
  printf("Average steps per day: %.1f\n", average_steps);

  // Check if the target number of steps was met
  int days_met_target = 0;
  for (int i = 0; i < NUM_DAYS_TO_TRACK; i++) {
    if (steps_taken[i] >= TARGET_STEPS_PER_DAY) {
      days_met_target++;
    }
  }

  // Display whether the target number of steps was met
  printf("\n");
  if (days_met_target >= NUM_DAYS_TO_TRACK / 2) {
    printf("Congratulations! You met your target number of steps.\n");
  } else {
    printf("Keep up the good work! Aim to meet your target number of steps more often.\n");
  }

  return 0;
}
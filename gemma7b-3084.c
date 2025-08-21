//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX_STEPS 1000

typedef struct C_Fitness_Tracker {
  int steps_taken;
  float distance_covered;
  int calories_burned;
  char mood;
} C_Fitness_Tracker;

int main() {
  C_Fitness_Tracker tracker;
  tracker.steps_taken = 0;
  tracker.distance_covered = 0.0f;
  tracker.calories_burned = 0;
  tracker.mood = 'A';

  printf("Welcome to the C Fitness Tracker!\n");

  // Loop to simulate walking
  for (int i = 0; i < MAX_STEPS; i++) {
    tracker.steps_taken++;
    tracker.distance_covered += 0.05f;
    tracker.calories_burned++;

    // Check if the user is happy or sad
    if (tracker.steps_taken % 200 == 0) {
      tracker.mood = 'H';
    } else {
      tracker.mood = 'S';
    }

    // Print the current status
    printf("Steps taken: %d\n", tracker.steps_taken);
    printf("Distance covered: %.2f miles\n", tracker.distance_covered);
    printf("Calories burned: %d\n", tracker.calories_burned);
    printf("Mood: %c\n", tracker.mood);

    // Pause for 1 second
    sleep(1);
  }

  // Final summary
  printf("Congratulations! You have completed your walk!\n");
  printf("Total steps taken: %d\n", tracker.steps_taken);
  printf("Total distance covered: %.2f miles\n", tracker.distance_covered);
  printf("Total calories burned: %d\n", tracker.calories_burned);

  return 0;
}
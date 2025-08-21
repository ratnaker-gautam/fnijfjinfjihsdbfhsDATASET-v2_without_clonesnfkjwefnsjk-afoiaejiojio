//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int steps;
  int calories;
  int distance;
  int active_minutes;
  int goal;
} FitnessTracker;

FitnessTracker tracker;

void display_tracker() {
  printf("\n");
  printf("----------------------\n");
  printf("Fitness Tracker Data\n");
  printf("----------------------\n");
  printf("Steps: %d\n", tracker.steps);
  printf("Calories: %d\n", tracker.calories);
  printf("Distance: %d meters\n", tracker.distance);
  printf("Active Minutes: %d minutes\n", tracker.active_minutes);
  printf("Goal: %d steps\n", tracker.goal);
}

void update_tracker(int steps, int calories, int distance, int active_minutes) {
  tracker.steps += steps;
  tracker.calories += calories;
  tracker.distance += distance;
  tracker.active_minutes += active_minutes;
}

int main() {
  printf("Welcome to Linus Torvalds Fitness Tracker!\n");
  printf("Let's kick this thing into gear!\n");

  memset(&tracker, 0, sizeof(FitnessTracker));
  tracker.goal = 10000;

  int option;
  do {
    printf("\n");
    printf("-----------------------\n");
    printf("Fitness Tracker Menu\n");
    printf("-----------------------\n");
    printf("1. Display Tracker Data\n");
    printf("2. Update Tracker Data\n");
    printf("3. Set Fitness Goal\n");
    printf("4. Exit\n");
    printf("Enter your option: ");
    scanf("%d", &option);

    switch (option) {
      case 1:
        display_tracker();
        break;
      case 2:
        int steps, calories, distance, active_minutes;
        printf("Enter steps: ");
        scanf("%d", &steps);
        printf("Enter calories: ");
        scanf("%d", &calories);
        printf("Enter distance (meters): ");
        scanf("%d", &distance);
        printf("Enter active minutes: ");
        scanf("%d", &active_minutes);
        update_tracker(steps, calories, distance, active_minutes);
        printf("Tracker data updated!\n");
        break;
      case 3:
        int goal;
        printf("Enter fitness goal (steps): ");
        scanf("%d", &goal);
        tracker.goal = goal;
        printf("Fitness goal set to %d steps!\n", goal);
        break;
      case 4:
        printf("Quitting Fitness Tracker...See you later!\n");
        break;
      default:
        printf("Invalid option. Please choose from the menu.\n");
    }
  } while (option != 4);

  return 0;
}
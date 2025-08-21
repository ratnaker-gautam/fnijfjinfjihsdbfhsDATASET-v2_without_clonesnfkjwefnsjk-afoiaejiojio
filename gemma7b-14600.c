//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void main() {
  int heartRate = 0, stepsTaken = 0, caloriesBurned = 0;
  char input = ' ';

  // Initialize variables
  heartRate = 70;
  stepsTaken = 1000;
  caloriesBurned = 1000 * heartRate / 2;

  // Loop until user enters 'q'
  while (input != 'q') {
    // Get user input
    scanf("Enter command: ", &input);

    // Process input
    switch (input) {
      case 'h':
        printf("Your current heart rate is: %d\n", heartRate);
        break;
      case 's':
        printf("Number of steps taken today: %d\n", stepsTaken);
        break;
      case 'c':
        printf("Total calories burned today: %d\n", caloriesBurned);
        break;
      case 'a':
        heartRate++;
        printf("Heart rate increased to: %d\n", heartRate);
        break;
      case 'd':
        heartRate--;
        printf("Heart rate decreased to: %d\n", heartRate);
        break;
      case 't':
        stepsTaken++;
        printf("Number of steps taken increased to: %d\n", stepsTaken);
        break;
      case 'b':
        stepsTaken--;
        printf("Number of steps taken decreased to: %d\n", stepsTaken);
        break;
      case 'q':
        printf("Goodbye!\n");
        break;
      default:
        printf("Invalid command.\n");
    }
  }

  return 0;
}
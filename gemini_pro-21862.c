//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Declare the variables
  int x, y, direction;

  // Initialize the variables
  x = 0;
  y = 0;
  direction = 0;

  // Print the welcome message
  printf("Welcome to the GPS Navigation Simulation!\n");

  // Start the main loop
  while (1) {
    // Get the user's input
    printf("Enter a command (n, s, e, w, q): ");
    char command = getchar();

    // Check the user's input
    switch (command) {
      case 'n':
        y++;
        printf("You are now at (%d, %d).\n", x, y);
        break;
      case 's':
        y--;
        printf("You are now at (%d, %d).\n", x, y);
        break;
      case 'e':
        x++;
        printf("You are now at (%d, %d).\n", x, y);
        break;
      case 'w':
        x--;
        printf("You are now at (%d, %d).\n", x, y);
        break;
      case 'q':
        printf("Goodbye!\n");
        return 0;
      default:
        printf("Invalid command.\n");
        break;
    }

    // Generate a random event
    int event = rand() % 10;

    // Check the random event
    switch (event) {
      case 0:
        printf("You have encountered a traffic jam. You are now stuck in traffic.\n");
        break;
      case 1:
        printf("You have encountered a construction zone. You are now delayed by 10 minutes.\n");
        break;
      case 2:
        printf("You have encountered a police checkpoint. You are now delayed by 5 minutes.\n");
        break;
      case 3:
        printf("You have encountered a school zone. You are now delayed by 2 minutes.\n");
        break;
      case 4:
        printf("You have encountered a pedestrian crossing. You are now delayed by 1 minute.\n");
        break;
      case 5:
        printf("You have encountered a red light. You are now delayed by 30 seconds.\n");
        break;
      case 6:
        printf("You have encountered a green light. You are now clear to proceed.\n");
        break;
      case 7:
        printf("You have encountered a yellow light. You should proceed with caution.\n");
        break;
      case 8:
        printf("You have encountered a stop sign. You must come to a complete stop.\n");
        break;
      case 9:
        printf("You have encountered a yield sign. You must yield to oncoming traffic.\n");
        break;
    }
  }

  // Return 0 to indicate successful execution
  return 0;
}
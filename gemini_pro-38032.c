//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define the drone's movements
#define UP    'w'
#define DOWN  's'
#define LEFT  'a'
#define RIGHT 'd'
#define HOVER 'h'
#define QUIT  'q'

// Define the drone's speeds
#define SLOW   10
#define MEDIUM 20
#define FAST   30

// Main function
int main() {
  // Initialize the drone's position and speed
  int x = 0, y = 0, z = 0;
  int speed = MEDIUM;

  // Print a welcome message
  printf("Welcome to the Drone Remote Control Simulator!\n");
  printf("Use the following keys to control the drone:\n");
  printf("  w - Up\n");
  printf("  s - Down\n");
  printf("  a - Left\n");
  printf("  d - Right\n");
  printf("  h - Hover\n");
  printf("  q - Quit\n");

  // Main loop
  while (1) {
    // Get the user's input
    char input = getchar();

    // Process the user's input
    switch (input) {
      case UP:
        z += speed;
        printf("The drone is now at (%d, %d, %d).\n", x, y, z);
        break;
      case DOWN:
        z -= speed;
        printf("The drone is now at (%d, %d, %d).\n", x, y, z);
        break;
      case LEFT:
        x -= speed;
        printf("The drone is now at (%d, %d, %d).\n", x, y, z);
        break;
      case RIGHT:
        x += speed;
        printf("The drone is now at (%d, %d, %d).\n", x, y, z);
        break;
      case HOVER:
        printf("The drone is now hovering at (%d, %d, %d).\n", x, y, z);
        break;
      case QUIT:
        printf("Goodbye!\n");
        return 0;
      default:
        printf("Invalid input. Please try again.\n");
    }
  }

  return 0;
}
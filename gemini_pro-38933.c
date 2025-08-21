//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the screen size
#define WIDTH 80
#define HEIGHT 24

// Define the ball's initial position and velocity
#define X_INIT 40
#define Y_INIT 12
#define X_VEL 2
#define Y_VEL 1

// Define the gravity constant
#define GRAVITY 0.1

// Define the maximum number of iterations
#define MAX_ITERATIONS 1000

// Define the ball's radius
#define RADIUS 2

// Define the colors
#define BLACK 0
#define WHITE 255

// Create the screen buffer
unsigned char screen[HEIGHT][WIDTH];

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the screen buffer
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      screen[y][x] = BLACK;
    }
  }

  // Initialize the ball's position and velocity
  int x = X_INIT;
  int y = Y_INIT;
  int x_vel = X_VEL;
  int y_vel = Y_VEL;

  // Main loop
  for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
    // Clear the screen
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        screen[y][x] = BLACK;
      }
    }

    // Draw the ball
    for (int y_offset = -RADIUS; y_offset <= RADIUS; y_offset++) {
      for (int x_offset = -RADIUS; x_offset <= RADIUS; x_offset++) {
        if (x_offset * x_offset + y_offset * y_offset <= RADIUS * RADIUS) {
          screen[y + y_offset][x + x_offset] = WHITE;
        }
      }
    }

    // Update the ball's position and velocity
    x += x_vel;
    y += y_vel;
    y_vel += GRAVITY;

    // Check if the ball has hit the ground
    if (y >= HEIGHT - RADIUS) {
      y_vel = -y_vel;
    }

    // Check if the ball has hit the left or right wall
    if (x <= RADIUS || x >= WIDTH - RADIUS) {
      x_vel = -x_vel;
    }

    // Display the screen
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        printf("%c", screen[y][x] ? '#' : ' ');
      }
      printf("\n");
    }

    // Sleep for a bit
    usleep(10000);
  }

  return 0;
}
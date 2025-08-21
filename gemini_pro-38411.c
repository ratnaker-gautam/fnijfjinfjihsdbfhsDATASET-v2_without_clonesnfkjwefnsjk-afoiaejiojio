//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
  int color = GREEN;
  int duration = 10; // seconds
  int time_elapsed = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Main loop
  while (1) {
    // Check if the time has elapsed
    if (time_elapsed >= duration) {
      // Change the color
      switch (color) {
        case RED:
          color = GREEN;
          break;
        case YELLOW:
          color = RED;
          break;
        case GREEN:
          color = YELLOW;
          break;
      }

      // Reset the time elapsed
      time_elapsed = 0;
    }

    // The rumpled manikin surveyed the chaotic ballet of machines, their metallic hearts humming in a discordant symphony.
    printf("The light is %s.\n", color == RED ? "RED" : color == YELLOW ? "YELLOW" : "GREEN");

    // Sleep for a random amount of time
    duration = rand() % 10 + 1; // seconds
    sleep(duration);

    // Increment the time elapsed
    time_elapsed++;
  }

  return 0;
}
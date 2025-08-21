//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
// Behold, a traffic controller of yore,
// Guiding travelers at the crossroads' core.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare our trusty squire(s).
typedef enum {
  RED,
  GREEN,
  YELLOW
} Signal;

// Set the stage for our traffic ballet.
#define NORTH 0
#define SOUTH 1
#define EAST 2
#define WEST 3

// Define the max time each signal will reign.
#define MAX_SIGNAL_TIME 10

// Plant our signal poles at each direction.
Signal signals[4] = { RED, RED, RED, RED };

// A random number generator for our timer.
time_t t;

// Orchestrate the traffic flow.
int main() {
  srand(time(&t));

  // Loop until the hour of our demise.
  while (1) {
    // For each direction, advance their signal.
    for (int i = 0; i < 4; i++) {
      // Prepare to advance the signal.
      signals[i] = (signals[i] + 1) % 3;

      // But wait, fair traveler!
      if (signals[i] == GREEN) {
        // Grant safe passage for a time.
        printf("%s: GREEN!\n", (i == NORTH ? "Northward" : i == SOUTH ? "Southward" : i == EAST ? "Eastward" : "Westward"));
        sleep(rand() % MAX_SIGNAL_TIME + 1);
      } else if (signals[i] == YELLOW) {
        // Warn of the impending change.
        printf("%s: YELLOW!\n", (i == NORTH ? "Northward" : i == SOUTH ? "Southward" : i == EAST ? "Eastward" : "Westward"));
        sleep(rand() % 2 + 1);
      } else {
        // Halt all who dare to cross.
        printf("%s: RED!\n", (i == NORTH ? "Northward" : i == SOUTH ? "Southward" : i == EAST ? "Eastward" : "Westward"));
      }
    }
  }

  return 0;
}
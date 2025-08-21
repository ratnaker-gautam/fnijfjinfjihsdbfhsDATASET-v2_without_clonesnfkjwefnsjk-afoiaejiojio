//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: artistic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main() {

  // Create a 2D array to store traffic light status
  int traffic_lights[5][5] = {{0, 0, 1, 0, 0},
                              {0, 1, 0, 0, 0},
                              {1, 0, 0, 0, 0},
                              {0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 1}};

  // Initialize the timer
  srand(time(NULL));
  int timer = 0;

  // Simulate traffic flow for 5 minutes
  for (int minutes = 0; minutes < 5; minutes++) {
    // Iterate over each traffic light and update its status
    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        // Randomly change the status of the traffic light after a certain time
        if (rand() % 20 == 0) {
          traffic_lights[i][j] = (traffic_lights[i][j] + 1) % 3;
        }
      }
    }

    // Display the traffic light status
    printf("Traffic light status at time %d:", timer);
    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        switch (traffic_lights[i][j]) {
          case 0:
            printf(" (Red)");
            break;
          case 1:
            printf(" (Yellow)");
            break;
          case 2:
            printf(" (Green)");
            break;
        }
      }
      printf("\n");
    }

    // Increment the timer
    timer++;
  }

  return 0;
}
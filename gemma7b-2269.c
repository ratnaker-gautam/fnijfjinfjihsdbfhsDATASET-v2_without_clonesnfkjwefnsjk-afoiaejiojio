//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Define the traffic light controller
  int trafficLightController(int currentLight, int nextLight) {
    switch (currentLight) {
      case 0:
        return nextLight == 1 ? 2 : 0;
      case 1:
        return nextLight == 2 ? 0 : 1;
      case 2:
        return nextLight == 0 ? 1 : 2;
    }
  }

  // Create a 2D array to simulate traffic flow
  int trafficFlow[5][5] = {{0, 1, 0, 0, 0},
                             {1, 0, 1, 0, 0},
                             {0, 0, 1, 0, 0},
                             {0, 0, 0, 1, 0},
                             {0, 0, 0, 0, 1}};

  // Simulate traffic flow for 10 iterations
  for (int i = 0; i < 10; i++) {
    // Iterate over the traffic grid
    for (int r = 0; r < 5; r++) {
      for (int c = 0; c < 5; c++) {
        // Get the current light status
        int currentLight = trafficFlow[r][c] & 1;

        // Get the next light status
        int nextLight = trafficFlow[r][c] >> 1;

        // Change the light status if necessary
        if (trafficLightController(currentLight, nextLight) != currentLight) {
          trafficFlow[r][c] &= ~1;
          trafficFlow[r][c] |= trafficLightController(currentLight, nextLight);
        }
      }
    }
  }

  // Print the traffic flow after simulation
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 5; c++) {
      printf("%d ", trafficFlow[r][c] & 1);
    }
    printf("\n");
  }

  return 0;
}
//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

void main() {
  printf("Traffic Flow Simulation\n");

  // Grid parameters
  int grid_size = 25;
  int num_steps = 100;

  // Create random traffic flow
  int traffic_flow[grid_size][grid_size];
  for (int i = 0; i < grid_size; i++) {
    for (int j = 0; j < grid_size; j++) {
      traffic_flow[i][j] = rand() % 10;
    }
  }

  // Simulate traffic flow
  for (int step = 0; step < num_steps; step++) {
    int traffic[grid_size][grid_size];

    // Update traffic based on current traffic flow
    for (int i = 0; i < grid_size; i++) {
      for (int j = 0; j < grid_size; j++) {
        int traffic_in = traffic_flow[i][j];
        int traffic_out = 0;

        // Calculate traffic out
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (k == 0 && l == 0) {
              continue;
            }

            int neighbor_i = i + k;
            int neighbor_j = j + l;

            if (neighbor_i < 0 || neighbor_i >= grid_size || neighbor_j < 0 || neighbor_j >= grid_size) {
              continue;
            }

            traffic_out += traffic[neighbor_i][neighbor_j];
          }
        }

        traffic[i][j] = traffic_in - traffic_out;
      }
    }

    // Update traffic flow
    for (int i = 0; i < grid_size; i++) {
      for (int j = 0; j < grid_size; j++) {
        traffic_flow[i][j] = traffic[i][j];
      }
    }

    // Visualize traffic
    for (int i = 0; i < grid_size; i++) {
      for (int j = 0; j < grid_size; j++) {
        printf("%d ", traffic[i][j]);
      }
      printf("\n");
    }
  }
}
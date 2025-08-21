//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
/*
 * Percolation Simulator
 *
 * Simulates the percolation of water through a network of pipes.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PIPES 100 // Number of pipes in the network
#define PIPE_LENGTH 5 // Length of each pipe (in feet)
#define PIPE_WIDTH 2 // Width of each pipe (in inches)
#define FLOW_RATE 1 // Flow rate of water through each pipe (in gallons per minute)
#define TIME_STEP 1 // Time step for simulation (in minutes)

// Structure to represent a pipe
typedef struct {
  int id; // Unique identifier for the pipe
  int length; // Length of the pipe
  int width; // Width of the pipe
  float flow_rate; // Flow rate of water through the pipe
} pipe_t;

// Function to simulate the percolation of water through a pipe network
void percolate(pipe_t pipes[], int num_pipes) {
  // Initialize the water level at each pipe to 0
  for (int i = 0; i < num_pipes; i++) {
    pipes[i].flow_rate = 0;
  }

  // Simulate the flow of water through the pipes
  while (1) {
    // Check if all pipes are full
    int all_full = 1;
    for (int i = 0; i < num_pipes; i++) {
      if (pipes[i].flow_rate < FLOW_RATE) {
        all_full = 0;
        break;
      }
    }

    // If all pipes are full, break out of the loop
    if (all_full) {
      break;
    }

    // Otherwise, increment the water level at each pipe
    for (int i = 0; i < num_pipes; i++) {
      pipes[i].flow_rate += TIME_STEP;
    }
  }
}

int main() {
  // Create an array of pipes
  pipe_t pipes[NUM_PIPES];

  // Initialize the pipes
  for (int i = 0; i < NUM_PIPES; i++) {
    pipes[i].id = i;
    pipes[i].length = PIPE_LENGTH;
    pipes[i].width = PIPE_WIDTH;
    pipes[i].flow_rate = 0;
  }

  // Simulate the percolation of water through the pipes
  percolate(pipes, NUM_PIPES);

  // Print the water level at each pipe
  for (int i = 0; i < NUM_PIPES; i++) {
    printf("Pipe %d: %f\n", pipes[i].id, pipes[i].flow_rate);
  }

  return 0;
}
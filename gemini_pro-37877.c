//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
// Welcome to the Wasteland Traffic Light Controller 3000!

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

// Global variables for traffic light states
int north_south_state = 0; // 0 for red, 1 for green, 2 for yellow
int east_west_state = 0;

// Prototypes
void print_traffic_light();

int main() {
  // Initialize randomness
  srand(time(NULL));

  // Main loop
  while (1) {
    // Determine next state for north-south traffic light
    int next_north_south_state = (north_south_state + 1) % 3;

    // Determine next state for east-west traffic light
    int next_east_west_state = (east_west_state + 1) % 3;

    // Switch states if necessary
    if (next_north_south_state != north_south_state || next_east_west_state != east_west_state) {
      north_south_state = next_north_south_state;
      east_west_state = next_east_west_state;

      // Print traffic light
      print_traffic_light();

      // Sleep for a bit before switching again
      sleep(3);
    }
  }

  return 0;
}

// Function to print the traffic light
void print_traffic_light() {
  printf("\n\n");
  printf("          [|-----------|]\n");
  printf("         [| %s %s %s |]\n", north_south_state == 0 ? RED : RESET, north_south_state == 1 ? GREEN : RESET, north_south_state == 2 ? YELLOW : RESET);
  printf("         [|-----------|]\n\n");
  printf("               [|-----------|]\n");
  printf("             [| %s %s %s |]\n", east_west_state == 0 ? RED : RESET, east_west_state == 1 ? GREEN : RESET, east_west_state == 2 ? YELLOW : RESET);
  printf("               [|-----------|]\n");
}
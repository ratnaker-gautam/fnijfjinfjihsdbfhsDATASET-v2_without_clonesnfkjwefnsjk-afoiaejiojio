//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: post-apocalyptic
/*
 * GPS Navigation Simulation Program
 *
 * Description: A program that simulates GPS navigation in a post-apocalyptic world.
 * The program uses a simple GPS system that calculates the distance and direction
 * to a destination based on the user's current location and the destination's
 * coordinates.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the grid
#define GRID_SIZE 100

// Define the coordinates of the destination
#define DEST_X 20
#define DEST_Y 50

// Define the user's current location
int current_x, current_y;

// Define the distance to the destination
double distance;

// Define the direction to the destination
char direction;

// Function to calculate the distance and direction to the destination
void calculate_distance(int x, int y) {
  distance = sqrt((DEST_X - x) * (DEST_X - x) + (DEST_Y - y) * (DEST_Y - y));
  direction = (x > DEST_X) ? 'E' : (x < DEST_X) ? 'W' : (y > DEST_Y) ? 'S' : 'N';
}

// Function to display the distance and direction to the destination
void display_distance() {
  printf("Distance: %f km\n", distance);
  printf("Direction: %c\n", direction);
}

int main() {
  // Set the current location to the center of the grid
  current_x = GRID_SIZE / 2;
  current_y = GRID_SIZE / 2;

  // Calculate the distance and direction to the destination
  calculate_distance(current_x, current_y);

  // Display the distance and direction to the destination
  display_distance();

  return 0;
}
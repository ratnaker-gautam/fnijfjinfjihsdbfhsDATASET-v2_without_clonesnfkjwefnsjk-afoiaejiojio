//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Define the number of points to generate
#define POINTS 1000

// Define the range of the random numbers
#define MIN 0
#define MAX 100

// Define the probability distribution for the points
#define DISTRIBUTION 0.5 // 50% chance of each point being in the range [MIN, MAX]

// Define the function to generate random points
void generate_points(int *points, int num_points) {
  int i;
  for (i = 0; i < num_points; i++) {
    // Generate a random number between MIN and MAX
    int random = rand() % (MAX - MIN + 1) + MIN;
    // Check if the point is within the range
    if (random < DISTRIBUTION) {
      // If the point is within the range, add it to the list
      points[i] = random;
    }
  }
}

// Define the function to calculate the mean and standard deviation
void calculate_stats(int *points, int num_points) {
  int sum = 0;
  int sum_squared = 0;
  int i;
  for (i = 0; i < num_points; i++) {
    sum += points[i];
    sum_squared += points[i] * points[i];
  }
  double mean = (double)sum / num_points;
  double stddev = sqrt(sum_squared / num_points - mean * mean);
  printf("Mean: %f\n", mean);
  printf("Standard Deviation: %f\n", stddev);
}

int main() {
  int points[POINTS];
  generate_points(points, POINTS);
  calculate_stats(points, POINTS);
  return 0;
}
//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 5
#define GRAVITY_CONSTANT 6.674e-11

// Define the mass of each planet
double mass[NUM_PLANETS] = {1e24, 1e25, 1e26, 1e27, 1e28};

// Define the position of each planet in a 2D array
double x[NUM_PLANETS][2] = {{1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 0}};

// Define the velocity of each planet in a 2D array
double v[NUM_PLANETS][2] = {{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}};

// Calculate the acceleration of each planet due to gravity
double a[NUM_PLANETS][2] = {0};

void calculate_acceleration()
{
  for (int i = 0; i < NUM_PLANETS; i++)
  {
    for (int j = 0; j < NUM_PLANETS; j++)
    {
      if (i != j)
      {
        double dx = x[i][0] - x[j][0];
        double dy = x[i][1] - x[j][1];

        double distance = sqrt(dx * dx + dy * dy);

        double force = mass[j] * GRAVITY_CONSTANT * mass[i] / distance * distance;

        a[i][0] += force * dx / mass[i];
        a[i][1] += force * dy / mass[i];
      }
    }
  }
}

int main()
{
  calculate_acceleration();

  // Print the acceleration of each planet
  for (int i = 0; i < NUM_PLANETS; i++)
  {
    printf("Planet %d: acceleration (%f, %f)\n", i, a[i][0], a[i][1]);
  }

  return 0;
}
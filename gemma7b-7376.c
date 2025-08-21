//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct Planet {
  char name[20];
  double mass;
  double x, y, z;
  double vx, vy, vz;
} Planet;

int main()
{
  // Create an array of planets
  Planet planets[] = {
    {"Sun", 1e30, 0, 0, 0, 0, 0},
    {"Earth", 5.972e24, 1.518e11, 0, 0, 0, 0},
    {"Mars", 0.643e24, 2.48e11, 0, 0, 0, 0},
    {"Jupiter", 5.9e24, 5.20e11, 0, 0, 0, 0},
    {"Saturn", 5.68e24, 9.54e11, 0, 0, 0, 0},
    {"Uranus", 4.83e24, 1.72e12, 0, 0, 0, 0},
    {"Neptune", 1.02e24, 2.28e12, 0, 0, 0, 0}
  };

  // Calculate the gravitational force between each pair of planets
  for (int i = 0; i < 7; i++)
  {
    for (int j = 0; j < 7; j++)
    {
      if (i != j)
      {
        double dx = planets[i].x - planets[j].x;
        double dy = planets[i].y - planets[j].y;
        double dz = planets[i].z - planets[j].z;

        double distance = sqrt(dx * dx + dy * dy + dz * dz);

        double force = G * planets[i].mass * planets[j].mass / distance * distance;

        // Apply the force to each planet
        planets[i].vx += force * dx / planets[i].mass;
        planets[i].vy += force * dy / planets[i].mass;
        planets[i].vz += force * dz / planets[i].mass;

        planets[j].vx -= force * dx / planets[j].mass;
        planets[j].vy -= force * dy / planets[j].mass;
        planets[j].vz -= force * dz / planets[j].mass;
      }
    }
  }

  // Simulate the motion of the planets
  for (int t = 0; t < 1000; t++)
  {
    for (int i = 0; i < 7; i++)
    {
      planets[i].x += planets[i].vx * t / 1000;
      planets[i].y += planets[i].vy * t / 1000;
      planets[i].z += planets[i].vz * t / 1000;
    }
  }

  // Print the positions of the planets
  for (int i = 0; i < 7; i++)
  {
    printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
  }

  return 0;
}
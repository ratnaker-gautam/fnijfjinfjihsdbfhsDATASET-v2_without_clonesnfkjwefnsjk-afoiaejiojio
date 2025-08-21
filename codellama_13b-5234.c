//Code Llama-13B DATASET v1.0 Category: Simulation of the Solar System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Define the planets
  struct planet {
    char name[30];
    float distance_from_sun;
    float mass;
    float gravity;
  };

  // Define the sun
  struct planet sun = {
    .name = "Sun",
    .distance_from_sun = 0,
    .mass = 1.989e30,
    .gravity = 274
  };

  // Define the planets
  struct planet planets[] = {
    {
      .name = "Mercury",
      .distance_from_sun = 57.9e6,
      .mass = 3.302e23,
      .gravity = 3.7
    },
    {
      .name = "Venus",
      .distance_from_sun = 108.2e6,
      .mass = 4.869e24,
      .gravity = 8.87
    },
    {
      .name = "Earth",
      .distance_from_sun = 149.6e6,
      .mass = 5.972e24,
      .gravity = 9.81
    },
    {
      .name = "Mars",
      .distance_from_sun = 227.9e6,
      .mass = 6.4185e23,
      .gravity = 3.71
    },
    {
      .name = "Jupiter",
      .distance_from_sun = 778.3e6,
      .mass = 1.898e27,
      .gravity = 24.79
    },
    {
      .name = "Saturn",
      .distance_from_sun = 1.43e9,
      .mass = 5.684e26,
      .gravity = 10.44
    },
    {
      .name = "Uranus",
      .distance_from_sun = 2.87e9,
      .mass = 8.681e25,
      .gravity = 8.69
    },
    {
      .name = "Neptune",
      .distance_from_sun = 4.46e9,
      .mass = 1.024e26,
      .gravity = 11.15
    }
  };

  // Define the number of planets
  int num_planets = sizeof(planets) / sizeof(planets[0]);

  // Print the planets
  for (int i = 0; i < num_planets; i++) {
    printf("%s\n", planets[i].name);
    printf("Distance from sun: %f\n", planets[i].distance_from_sun);
    printf("Mass: %f\n", planets[i].mass);
    printf("Gravity: %f\n", planets[i].gravity);
    printf("\n");
  }

  return 0;
}
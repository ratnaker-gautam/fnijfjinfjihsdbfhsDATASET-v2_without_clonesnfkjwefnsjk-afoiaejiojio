//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Physical constants
#define G 6.674e-11 // Gravitational constant
#define M_EARTH 5.972e24 // Mass of Earth
#define R_EARTH 6.371e6 // Radius of Earth

// Simulation parameters
#define DT 3600.0 // Time step (1 hour)
#define T_MAX 86400.0 // Simulation time (1 day)

// Initialize the simulation
double x[100]; // Array of x-coordinates
double y[100]; // Array of y-coordinates
double m[100]; // Array of masses
int n_bodies = 0; // Number of bodies

void add_body(double mass, double x_pos, double y_pos) {
  m[n_bodies] = mass;
  x[n_bodies] = x_pos;
  y[n_bodies] = y_pos;
  n_bodies++;
}

// Update the positions and velocities of the bodies
void update_bodies() {
  for (int i = 0; i < n_bodies; i++) {
    // Calculate the acceleration on body i due to all other bodies
    double ax = 0.0;
    double ay = 0.0;
    for (int j = 0; j < n_bodies; j++) {
      if (i == j) continue;
      double dx = x[j] - x[i];
      double dy = y[j] - y[i];
      double r = sqrt(dx*dx + dy*dy);
      double f = G * m[i] * m[j] / (r*r);
      ax += f * dx / r;
      ay += f * dy / r;
    }

    // Update the velocity and position of body i
    x[i] += ax * DT;
    y[i] += ay * DT;
  }
}

// Plot the positions of the bodies
void plot_bodies() {
  // Clear the screen
  system("clear");

  // Draw the bodies
  for (int i = 0; i < n_bodies; i++) {
    printf("o");
  }

  // Draw the axes
  printf("\n");
  for (int i = 0; i < 100; i++) {
    printf("-");
  }
  printf("\n");
}

int main() {
  // Add the Earth to the simulation
  add_body(M_EARTH, 0.0, 0.0);

  // Add a moon to the simulation
  add_body(7.348e22, 3.844e8, 0.0);

  // Run the simulation
  for (double t = 0.0; t < T_MAX; t += DT) {
    update_bodies();
    plot_bodies();
  }

  return 0;
}
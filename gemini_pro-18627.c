//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

struct planet {
  double mass;
  double radius;
  double x;
  double y;
  double vx;
  double vy;
};

const double G = 6.6743e-11;  // Gravitational constant Nm^2/kg^2

void update_velocity(struct planet *p1, struct planet *p2) {
  // Calculate the force between the two planets
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double r = sqrt(dx * dx + dy * dy);
  double f = G * p1->mass * p2->mass / (r * r);

  // Update the velocity of the first planet
  p1->vx += f * dx / r / p1->mass;
  p1->vy += f * dy / r / p1->mass;

  // Update the velocity of the second planet
  p2->vx -= f * dx / r / p2->mass;
  p2->vy -= f * dy / r / p2->mass;
}

void update_position(struct planet *p, double dt) {
  // Update the position of the planet
  p->x += p->vx * dt;
  p->y += p->vy * dt;
}

int main() {
  // Initialize the planets
  struct planet p1 = {1e28, 6.371e6, 0, 0, 0, 0};
  struct planet p2 = {1e24, 3.476e6, 1e11, 0, 0, 7000};
  struct planet p3 = {1e25, 7.1492e7, -2e11, 0, 1000, 0};

  // Simulation parameters
  double dt = 3600;  // Time step in seconds
  double t_end = 3600 * 24 * 365;  // End time in seconds

  // Main simulation loop
  for (double t = 0; t < t_end; t += dt) {
    // Update the velocity of each planet
    update_velocity(&p1, &p2);
    update_velocity(&p1, &p3);
    update_velocity(&p2, &p3);

    // Update the position of each planet
    update_position(&p1, dt);
    update_position(&p2, dt);
    update_position(&p3, dt);

    // Print the positions of the planets
    printf("%lf %lf %lf %lf %lf %lf\n", p1.x, p1.y, p1.vx, p1.vy, p2.x, p2.y, p2.vx, p2.vy, p3.x, p3.y, p3.vx, p3.vy);
  }

  return 0;
}
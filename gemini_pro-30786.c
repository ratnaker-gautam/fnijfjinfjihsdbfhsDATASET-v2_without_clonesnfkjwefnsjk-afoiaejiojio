//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} body;

body Sun;
body Earth;
body Moon;
double G = 6.674e-11;
double dt = 86400;

void init(void) {
  Sun.mass = 1.989e30;
  Sun.x = 0;
  Sun.y = 0;
  Sun.z = 0;
  Sun.vx = 0;
  Sun.vy = 0;
  Sun.vz = 0;

  Earth.mass = 5.972e24;
  Earth.x = 1.496e11;
  Earth.y = 0;
  Earth.z = 0;
  Earth.vx = 0;
  Earth.vy = 30e3;
  Earth.vz = 0;

  Moon.mass = 7.348e22;
  Moon.x = 3.844e8;
  Moon.y = 0;
  Moon.z = 0;
  Moon.vx = 0;
  Moon.vy = 1.2e3;
  Moon.vz = 0;
}

void update(void) {
  // Calculate the forces on each body.
  double F_Earth_Sun_x = -G * Sun.mass * Earth.mass / pow(pow(Earth.x - Sun.x, 2) + pow(Earth.y - Sun.y, 2) + pow(Earth.z - Sun.z, 2), 1.5) * (Earth.x - Sun.x);
  double F_Earth_Sun_y = -G * Sun.mass * Earth.mass / pow(pow(Earth.x - Sun.x, 2) + pow(Earth.y - Sun.y, 2) + pow(Earth.z - Sun.z, 2), 1.5) * (Earth.y - Sun.y);
  double F_Earth_Sun_z = -G * Sun.mass * Earth.mass / pow(pow(Earth.x - Sun.x, 2) + pow(Earth.y - Sun.y, 2) + pow(Earth.z - Sun.z, 2), 1.5) * (Earth.z - Sun.z);

  double F_Moon_Earth_x = -G * Earth.mass * Moon.mass / pow(pow(Moon.x - Earth.x, 2) + pow(Moon.y - Earth.y, 2) + pow(Moon.z - Earth.z, 2), 1.5) * (Moon.x - Earth.x);
  double F_Moon_Earth_y = -G * Earth.mass * Moon.mass / pow(pow(Moon.x - Earth.x, 2) + pow(Moon.y - Earth.y, 2) + pow(Moon.z - Earth.z, 2), 1.5) * (Moon.y - Earth.y);
  double F_Moon_Earth_z = -G * Earth.mass * Moon.mass / pow(pow(Moon.x - Earth.x, 2) + pow(Moon.y - Earth.y, 2) + pow(Moon.z - Earth.z, 2), 1.5) * (Moon.z - Earth.z);

  // Update the velocities of each body.
  Earth.vx += F_Earth_Sun_x / Earth.mass * dt;
  Earth.vy += F_Earth_Sun_y / Earth.mass * dt;
  Earth.vz += F_Earth_Sun_z / Earth.mass * dt;

  Moon.vx += (F_Moon_Earth_x + F_Earth_Sun_x) / Moon.mass * dt;
  Moon.vy += (F_Moon_Earth_y + F_Earth_Sun_y) / Moon.mass * dt;
  Moon.vz += (F_Moon_Earth_z + F_Earth_Sun_z) / Moon.mass * dt;

  // Update the positions of each body.
  Earth.x += Earth.vx * dt;
  Earth.y += Earth.vy * dt;
  Earth.z += Earth.vz * dt;

  Moon.x += Moon.vx * dt;
  Moon.y += Moon.vy * dt;
  Moon.z += Moon.vz * dt;
}

int main(void) {
  // Initialize the simulation.
  init();

  // Run the simulation for 100 years.
  for (int i = 0; i < 100 * 365; i++) {
    // Update the state of the simulation.
    update();

    // Print the positions of the bodies.
    printf("Sun: %f, %f, %f\n", Sun.x, Sun.y, Sun.z);
    printf("Earth: %f, %f, %f\n", Earth.x, Earth.y, Earth.z);
    printf("Moon: %f, %f, %f\n", Moon.x, Moon.y, Moon.z);
  }

  return 0;
}
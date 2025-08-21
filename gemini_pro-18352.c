//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the physical constants
#define GRAVITY 9.81 // m/s^2
#define AIR_RESISTANCE 0.1 // kg/m

// Define the projectile's initial conditions
#define INITIAL_VELOCITY 10.0 // m/s
#define INITIAL_ANGLE 45.0 // degrees

// Define the time step
#define DT 0.01 // s

// Define the maximum number of iterations
#define MAX_ITERATIONS 1000

// Define the projectile's position and velocity
double x = 0.0; // m
double y = 0.0; // m
double vx = INITIAL_VELOCITY * cos(INITIAL_ANGLE * PI / 180.0); // m/s
double vy = INITIAL_VELOCITY * sin(INITIAL_ANGLE * PI / 180.0); // m/s

// Define the projectile's mass
double m = 1.0; // kg

// Define the air resistance coefficient
double k = AIR_RESISTANCE; // kg/m

// Define the time
double t = 0.0; // s

// Main function
int main() {
  // Initialize the projectile's position and velocity
  x = 0.0;
  y = 0.0;
  vx = INITIAL_VELOCITY * cos(INITIAL_ANGLE * PI / 180.0);
  vy = INITIAL_VELOCITY * sin(INITIAL_ANGLE * PI / 180.0);

  // Initialize the time
  t = 0.0;

  // Iterate over the time steps
  for (int i = 0; i < MAX_ITERATIONS; i++) {
    // Calculate the acceleration due to gravity
    double ax = 0.0; // m/s^2
    double ay = -GRAVITY; // m/s^2

    // Calculate the acceleration due to air resistance
    double arx = -k * vx; // m/s^2
    double ary = -k * vy; // m/s^2

    // Calculate the net acceleration
    double ax_net = ax + arx; // m/s^2
    double ay_net = ay + ary; // m/s^2

    // Update the velocity
    vx += ax_net * DT; // m/s
    vy += ay_net * DT; // m/s

    // Update the position
    x += vx * DT; // m
    y += vy * DT; // m

    // Update the time
    t += DT; // s

    // Print the projectile's position and velocity
    printf("t = %.2f s, x = %.2f m, y = %.2f m, vx = %.2f m/s, vy = %.2f m/s\n", t, x, y, vx, vy);
  }

  return 0;
}
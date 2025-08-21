//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11   // Gravitational constant (m^3 kg^-1 s^-2)
#define DT 10           // Time step (s)
#define NUM_PLANETS 10  // Number of planets

// Define the planet struct
typedef struct planet {
  double mass;        // Mass (kg)
  double radius;      // Radius (m)
  double x;           // X position (m)
  double y;           // Y position (m)
  double vx;          // X velocity (m/s)
  double vy;          // Y velocity (m/s)
} planet;

// Initialize the planets
planet planets[NUM_PLANETS] = {
  { 1.989e30, 6.371e6, 0.0, 0.0, 0.0, 0.0 },   // Sun
  { 3.302e23, 6.378e6, -5.79e10, 1.2e7, 0.0, -2.4e4 },   // Mercury
  { 4.869e24, 6.052e6, 1.082e11, -3.0e7, 0.0, -2.4e4 },   // Venus
  { 5.972e24, 6.371e6, 1.496e11, 0.0, 0.0, -3e4 },   // Earth
  { 6.417e23, 3.396e6, 2.279e11, 2.4e7, 0.0, -2.4e4 },   // Mars
  { 1.899e27, 7.149e7, 7.785e11, 0.0, 0.0, -1.3e4 },   // Jupiter
  { 5.685e26, 6.027e6, 1.434e12, 0.0, 0.0, -9e3 },   // Saturn
  { 8.683e25, 2.536e6, 2.875e12, 0.0, 0.0, -6e3 },   // Uranus
  { 1.024e26, 2.477e6, 4.504e12, 0.0, 0.0, -5e3 },   // Neptune
  { 1.303e22, 2.27e6, 5.913e12, 0.0, 0.0, -4e3 },   // Pluto
};

// Calculate the force between two planets
void calculate_force(planet *p1, planet *p2) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double r = sqrt(dx * dx + dy * dy);

  // Calculate the force using Newton's law of gravitation
  double f = G * p1->mass * p2->mass / (r * r);

  // Calculate the direction of the force
  double theta = atan2(dy, dx);

  // Apply the force to the planets
  p1->vx += f * cos(theta) / p1->mass * DT;
  p1->vy += f * sin(theta) / p1->mass * DT;
  p2->vx -= f * cos(theta) / p2->mass * DT;
  p2->vy -= f * sin(theta) / p2->mass * DT;
}

// Update the positions and velocities of the planets
void update_planets() {
  // Calculate the force between each pair of planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = i + 1; j < NUM_PLANETS; j++) {
      calculate_force(&planets[i], &planets[j]);
    }
  }

  // Update the positions and velocities of the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
  }
}

// Draw the planets
void draw_planets() {
  // Clear the screen
  system("clear");

  // Draw the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("\033[%d;%dH", (int) (planets[i].y / 1e7) + 1, (int) (planets[i].x / 1e7) + 1);
    printf("o");
  }
}

// Main function
int main() {
  // Run the simulation for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    update_planets();
    draw_planets();
  }

  return 0;
}
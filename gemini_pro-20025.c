//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the planets
#define PLANET_1_MASS 5.972e24
#define PLANET_2_MASS 1.899e27

// Define the radius of the planets
#define PLANET_1_RADIUS 6371000
#define PLANET_2_RADIUS 69911000

// Define the initial positions of the planets
#define PLANET_1_X 0
#define PLANET_1_Y 0
#define PLANET_2_X 1e8
#define PLANET_2_Y 0

// Define the initial velocities of the planets
#define PLANET_1_VX 0
#define PLANET_1_VY 0
#define PLANET_2_VX 0
#define PLANET_2_VY -100

// Define the timestep
#define DT 1

// Define the number of timesteps
#define NSTEPS 10000

// Define the file to write the data to
#define OUTPUT_FILE "data.csv"

// Define the structure of a planet
typedef struct {
  double mass;
  double radius;
  double x;
  double y;
  double vx;
  double vy;
} planet;

// Function to calculate the force between two planets
void calculate_force(planet *planet1, planet *planet2) {
  // Calculate the distance between the planets
  double dx = planet1->x - planet2->x;
  double dy = planet1->y - planet2->y;
  double distance = sqrt(dx * dx + dy * dy);

  // Calculate the force between the planets
  double force = G * planet1->mass * planet2->mass / (distance * distance);

  // Calculate the direction of the force
  double theta = atan2(dy, dx);

  // Calculate the x and y components of the force
  double fx = force * cos(theta);
  double fy = force * sin(theta);

  // Add the force to the planets
  planet1->vx += fx / planet1->mass * DT;
  planet1->vy += fy / planet1->mass * DT;
  planet2->vx -= fx / planet2->mass * DT;
  planet2->vy -= fy / planet2->mass * DT;
}

// Function to update the positions of the planets
void update_positions(planet *planet1, planet *planet2) {
  // Update the positions of the planets
  planet1->x += planet1->vx * DT;
  planet1->y += planet1->vy * DT;
  planet2->x += planet2->vx * DT;
  planet2->y += planet2->vy * DT;
}

// Function to write the data to a file
void write_data(planet *planet1, planet *planet2) {
  // Open the file
  FILE *fp = fopen(OUTPUT_FILE, "w");

  // Write the header
  fprintf(fp, "t,x1,y1,x2,y2\n");

  // Write the data
  for (int i = 0; i < NSTEPS; i++) {
    fprintf(fp, "%d,%lf,%lf,%lf,%lf\n", i, planet1->x, planet1->y, planet2->x, planet2->y);

    // Update the positions of the planets
    update_positions(planet1, planet2);
  }

  // Close the file
  fclose(fp);
}

// Main function
int main() {
  // Create the planets
  planet planet1 = {PLANET_1_MASS, PLANET_1_RADIUS, PLANET_1_X, PLANET_1_Y, PLANET_1_VX, PLANET_1_VY};
  planet planet2 = {PLANET_2_MASS, PLANET_2_RADIUS, PLANET_2_X, PLANET_2_Y, PLANET_2_VX, PLANET_2_VY};

  // Calculate the force between the planets
  calculate_force(&planet1, &planet2);

  // Update the positions of the planets
  update_positions(&planet1, &planet2);

  // Write the data to a file
  write_data(&planet1, &planet2);

  return 0;
}
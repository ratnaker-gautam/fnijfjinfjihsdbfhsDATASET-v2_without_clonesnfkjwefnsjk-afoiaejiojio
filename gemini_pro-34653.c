//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the number of planets
#define NUM_PLANETS 10

// Define the planet struct
typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Planet;

// Create an array of planets
Planet planets[NUM_PLANETS];

// Create a mutex to protect the planets array
pthread_mutex_t planets_mutex = PTHREAD_MUTEX_INITIALIZER;

// Create a thread function to calculate the force on each planet
void *calculate_force(void *arg) {
  // Get the planet index
  int i = (int)arg;

  // Calculate the force on the planet
  double fx = 0;
  double fy = 0;
  double fz = 0;
  for (int j = 0; j < NUM_PLANETS; j++) {
    if (i == j) {
      continue;
    }

    // Calculate the distance between the planets
    double dx = planets[i].x - planets[j].x;
    double dy = planets[i].y - planets[j].y;
    double dz = planets[i].z - planets[j].z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force between the planets
    double force = G * planets[i].mass * planets[j].mass / (distance * distance);

    // Add the force to the planet
    fx += force * dx / distance;
    fy += force * dy / distance;
    fz += force * dz / distance;
  }

  // Lock the mutex
  pthread_mutex_lock(&planets_mutex);

  // Update the planet's velocity
  planets[i].vx += fx / planets[i].mass;
  planets[i].vy += fy / planets[i].mass;
  planets[i].vz += fz / planets[i].mass;

  // Unlock the mutex
  pthread_mutex_unlock(&planets_mutex);

  return NULL;
}

int main() {
  // Initialize the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].mass = EARTH_MASS;
    planets[i].x = (i + 1) * EARTH_RADIUS;
    planets[i].y = 0;
    planets[i].z = 0;
    planets[i].vx = 0;
    planets[i].vy = 0;
    planets[i].vz = 0;
  }

  // Create a thread for each planet
  pthread_t threads[NUM_PLANETS];
  for (int i = 0; i < NUM_PLANETS; i++) {
    pthread_create(&threads[i], NULL, calculate_force, (void *)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_PLANETS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the planets' positions
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: x = %f, y = %f, z = %f\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
  }

  return 0;
}
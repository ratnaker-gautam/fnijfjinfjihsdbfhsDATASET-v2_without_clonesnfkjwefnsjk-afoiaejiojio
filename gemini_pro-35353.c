//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_PLANETS 100
#define MAX_DISTANCE 1000.0
#define GRAVITATIONAL_CONSTANT 0.00000000006674

typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Planet;

Planet planets[NUM_PLANETS];

void* update_planet(void* arg) {
  Planet* planet = (Planet*)arg;

  while (1) {
    // Calculate the gravitational force on the planet from all other planets.
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int i = 0; i < NUM_PLANETS; i++) {
      if (i == planet - planets) {
        continue;
      }

      double dx = planets[i].x - planet->x;
      double dy = planets[i].y - planet->y;
      double dz = planets[i].z - planet->z;
      double distance = sqrt(dx * dx + dy * dy + dz * dz);
      if (distance > MAX_DISTANCE) {
        continue;
      }

      double force = GRAVITATIONAL_CONSTANT * planet->mass * planets[i].mass / (distance * distance);
      fx += force * dx / distance;
      fy += force * dy / distance;
      fz += force * dz / distance;
    }

    // Update the planet's velocity and position.
    planet->vx += fx / planet->mass * 0.001;
    planet->vy += fy / planet->mass * 0.001;
    planet->vz += fz / planet->mass * 0.001;
    planet->x += planet->vx * 0.001;
    planet->y += planet->vy * 0.001;
    planet->z += planet->vz * 0.001;
  }

  return NULL;
}

int main() {
  // Initialize the planets.
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].mass = (double)rand() / (double)RAND_MAX;
    planets[i].x = (double)rand() / (double)RAND_MAX * MAX_DISTANCE;
    planets[i].y = (double)rand() / (double)RAND_MAX * MAX_DISTANCE;
    planets[i].z = (double)rand() / (double)RAND_MAX * MAX_DISTANCE;
    planets[i].vx = (double)rand() / (double)RAND_MAX * 10.0;
    planets[i].vy = (double)rand() / (double)RAND_MAX * 10.0;
    planets[i].vz = (double)rand() / (double)RAND_MAX * 10.0;
  }

  // Create a thread for each planet.
  pthread_t threads[NUM_PLANETS];
  for (int i = 0; i < NUM_PLANETS; i++) {
    pthread_create(&threads[i], NULL, update_planet, &planets[i]);
  }

  // Join the threads.
  for (int i = 0; i < NUM_PLANETS; i++) {
    pthread_join(threads[i], NULL);
  }

  return 0;
}
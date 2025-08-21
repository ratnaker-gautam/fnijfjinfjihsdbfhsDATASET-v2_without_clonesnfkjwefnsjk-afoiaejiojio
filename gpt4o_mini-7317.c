//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 5
#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for simulation
#define ITERATIONS 100 // Number of iterations for the simulation

typedef struct {
    double mass;
    double x, y;    // Position in space
    double vx, vy;  // Velocity in space
} Planet;

Planet planets[NUM_PLANETS];
pthread_mutex_t lock;

void* update_gravity(void* arg) {
    for (int t = 0; t < ITERATIONS; t++) {
        pthread_mutex_lock(&lock);
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = i + 1; j < NUM_PLANETS; j++) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                    double ax1 = force / planets[i].mass * (dx / distance);
                    double ay1 = force / planets[i].mass * (dy / distance);
                    double ax2 = force / planets[j].mass * (-dx / distance);
                    double ay2 = force / planets[j].mass * (-dy / distance);

                    planets[i].vx += ax1 * TIME_STEP;
                    planets[i].vy += ay1 * TIME_STEP;
                    planets[j].vx += ax2 * TIME_STEP;
                    planets[j].vy += ay2 * TIME_STEP;
                }
            }
        }

        // Update positions
        for (int i = 0; i < NUM_PLANETS; i++) {
            planets[i].x += planets[i].vx * TIME_STEP;
            planets[i].y += planets[i].vy * TIME_STEP;

            // Print the position of each planet
            printf("Planet %d: Position (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
        }
        printf("\n");
        pthread_mutex_unlock(&lock);
        usleep(100000); // Sleep for 0.1 seconds to slow down the output
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_PLANETS];
    pthread_mutex_init(&lock, NULL);

    // Initialize planets with random positions and masses
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (rand() % 10 + 1) * 1e24; // mass between 1e24 and 1e25 kg
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].vx = (rand() % 20 - 10) * 1e3; // velocity between -10 km/s and 10 km/s
        planets[i].vy = (rand() % 20 - 10) * 1e3;
    }

    // Create threads for gravitational updates
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_create(&threads[i], NULL, update_gravity, NULL);
    }

    // Join threads
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}
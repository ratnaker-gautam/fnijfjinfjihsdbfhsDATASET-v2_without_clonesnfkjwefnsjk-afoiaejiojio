//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 5
#define TIME_STEP 0.1
#define GRAVITY_CONSTANT 6.67430e-11

typedef struct {
    double mass;
    double position[3]; // x, y, z
    double velocity[3];
    double force[3];
} Planet;

Planet planets[NUM_PLANETS];
pthread_mutex_t lock;

// Function to initialize planets with random data
void initializePlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (rand() % 3000 + 1000) * 1e24; // Mass between 1000 and 4000 Earth masses
        planets[i].position[0] = (double)(rand() % 2000 - 1000); // Random x position
        planets[i].position[1] = (double)(rand() % 2000 - 1000); // Random y position
        planets[i].position[2] = (double)(rand() % 2000 - 1000); // Random z position
        planets[i].velocity[0] = (double)(rand() % 200 - 100) * 1e3; // Random x velocity
        planets[i].velocity[1] = (double)(rand() % 200 - 100) * 1e3; // Random y velocity
        planets[i].velocity[2] = (double)(rand() % 200 - 100) * 1e3; // Random z velocity
        planets[i].force[0] = planets[i].force[1] = planets[i].force[2] = 0.0;
    }
}

// Function to calculate the gravitational force between two planets
void* calculateForce(void* arg) {
    int planetIndex = *(int*)arg;
    double force[3] = {0.0, 0.0, 0.0};

    for (int j = 0; j < NUM_PLANETS; j++) {
        if (j != planetIndex) {
            double dx = planets[j].position[0] - planets[planetIndex].position[0];
            double dy = planets[j].position[1] - planets[planetIndex].position[1];
            double dz = planets[j].position[2] - planets[planetIndex].position[2];
            double distance = sqrt(dx*dx + dy*dy + dz*dz);

            if (distance > 0) {
                double forceMagnitude = (GRAVITY_CONSTANT * planets[planetIndex].mass * planets[j].mass) / (distance * distance);
                force[0] += forceMagnitude * (dx / distance);
                force[1] += forceMagnitude * (dy / distance);
                force[2] += forceMagnitude * (dz / distance);
            }
        }
    }

    pthread_mutex_lock(&lock);
    planets[planetIndex].force[0] = force[0];
    planets[planetIndex].force[1] = force[1];
    planets[planetIndex].force[2] = force[2];
    pthread_mutex_unlock(&lock);

    return NULL;
}

// Function to update the position and velocity of each planet
void updatePlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].velocity[0] += (planets[i].force[0] / planets[i].mass) * TIME_STEP;
        planets[i].velocity[1] += (planets[i].force[1] / planets[i].mass) * TIME_STEP;
        planets[i].velocity[2] += (planets[i].force[2] / planets[i].mass) * TIME_STEP;

        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
        planets[i].position[2] += planets[i].velocity[2] * TIME_STEP;
    }
}

// Function to display planet information
void displayPlanets() {
    printf("\nCurrent positions and velocities of planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position (%.2f, %.2f, %.2f), Velocity (%.2f, %.2f, %.2f)\n", 
               i,
               planets[i].position[0], 
               planets[i].position[1], 
               planets[i].position[2], 
               planets[i].velocity[0], 
               planets[i].velocity[1], 
               planets[i].velocity[2]);
    }
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);
    initializePlanets();

    for (int i = 0; i < 100; i++) { // Simulate for 100 time steps
        pthread_t threads[NUM_PLANETS];
        int indices[NUM_PLANETS];

        // Calculate force on each planet
        for (int j = 0; j < NUM_PLANETS; j++) {
            indices[j] = j;
            pthread_create(&threads[j], NULL, calculateForce, &indices[j]);
        }

        for (int j = 0; j < NUM_PLANETS; j++) {
            pthread_join(threads[j], NULL);
        }

        // Update the positions and velocities
        updatePlanets();
        
        // Display current state
        displayPlanets();
        
        // Sleep for a while to visualize the output
        usleep(100000); // Sleep for 0.1 seconds
    }

    pthread_mutex_destroy(&lock);
    return 0;
}
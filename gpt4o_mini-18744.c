//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define G 6.67430e-11  // gravitational constant
#define NUM_PLANETS 5  // number of planets
#define TIME_STEP 1e-3 // time step for simulation
#define NUM_STEPS 1000 // number of simulation steps

typedef struct {
    double x, y, z;   // position
    double vx, vy, vz; // velocity
    double mass;      // mass
    
} Planet;

Planet planets[NUM_PLANETS];

void* update_planet(void* arg) {
    int index = *((int*)arg);
    free(arg);
    
    for (int step = 0; step < NUM_STEPS; step++) {
        double ax = 0, ay = 0, az = 0;

        // Calculate gravitational forces from other planets
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (j != index) {
                double dx = planets[j].x - planets[index].x;
                double dy = planets[j].y - planets[index].y;
                double dz = planets[j].z - planets[index].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                if (distance == 0) continue;

                double force = (G * planets[index].mass * planets[j].mass) / (distance * distance);
                ax += force * dx / (distance * planets[index].mass);
                ay += force * dy / (distance * planets[index].mass);
                az += force * dz / (distance * planets[index].mass);
            }
        }

        // Update velocities based on accelerations
        planets[index].vx += ax * TIME_STEP;
        planets[index].vy += ay * TIME_STEP;
        planets[index].vz += az * TIME_STEP;

        // Update positions
        planets[index].x += planets[index].vx * TIME_STEP;
        planets[index].y += planets[index].vy * TIME_STEP;
        planets[index].z += planets[index].vz * TIME_STEP;

        usleep(1000); // Sleep to slow down the simulation for visibility
    }

    pthread_exit(0);
}

void initialize_planets() {
    // Initialize planets with random positions and velocities
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = (rand() % 200) - 100; // Random x position
        planets[i].y = (rand() % 200) - 100; // Random y position
        planets[i].z = (rand() % 200) - 100; // Random z position
        planets[i].vx = (rand() % 10) / 10.0; // Random x velocity
        planets[i].vy = (rand() % 10) / 10.0; // Random y velocity
        planets[i].vz = (rand() % 10) / 10.0; // Random z velocity
        planets[i].mass = (rand() % 50 + 1) * 1e24; // Random mass between 1e24 and 5e25 kg
    }
}

void print_simulation_state(int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position (%f, %f, %f), Velocity (%f, %f, %f), Mass %e\n",
               i,
               planets[i].x, planets[i].y, planets[i].z,
               planets[i].vx, planets[i].vy, planets[i].vz,
               planets[i].mass);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed random number generation
    initialize_planets();

    pthread_t threads[NUM_PLANETS];
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        int* index = malloc(sizeof(int));
        *index = i;
        if (pthread_create(&threads[i], NULL, update_planet, index)) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    for (int step = 0; step < NUM_STEPS; step++) {
        print_simulation_state(step);
        
        for (int i = 0; i < NUM_PLANETS; i++) {
            pthread_join(threads[i], NULL);
        }
    }

    printf("Simulation complete.\n");
    
    return 0;
}
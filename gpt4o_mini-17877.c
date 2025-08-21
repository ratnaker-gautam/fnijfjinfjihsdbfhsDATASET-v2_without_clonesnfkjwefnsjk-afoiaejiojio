//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define ORBIT_RADIUS 100 // Radius of the orbit for visualization
#define NUM_STEPS 100    // Number of steps for simulation
#define SUN_POS_X 0
#define SUN_POS_Y 0

typedef struct {
    const char *name;
    double speed; // Angle speed in radians
    double angle; // Current angle
    int id; // Planet ID
} Planet;

Planet planets[NUM_PLANETS];

void* simulate_orbit(void* arg) {
    Planet *planet = (Planet *)arg;
    
    for (int step = 0; step < NUM_STEPS; step++) {
        // Calculate new position
        planet->angle += planet->speed;

        // Calculate x, y using the angle and radius
        double x = ORBIT_RADIUS * cos(planet->angle);
        double y = ORBIT_RADIUS * sin(planet->angle);

        // Print the planet's position
        printf("Step %d: %s is at (%.2f, %.2f)\n", step, planet->name, x, y);

        // Delay to simulate real-time movement
        usleep(100000); // 100 ms
    }
    
    return NULL;
}

int main() {
    // Initialize planets with their properties
    planets[0] = (Planet){"Mercury", 0.1, 0, 0};
    planets[1] = (Planet){"Venus", 0.07, 0, 1};
    planets[2] = (Planet){"Earth", 0.05, 0, 2};
    planets[3] = (Planet){"Mars", 0.03, 0, 3};
    planets[4] = (Planet){"Jupiter", 0.01, 0, 4};
    planets[5] = (Planet){"Saturn", 0.008, 0, 5};
    planets[6] = (Planet){"Uranus", 0.005, 0, 6};
    planets[7] = (Planet){"Neptune", 0.004, 0, 7};

    pthread_t threads[NUM_PLANETS];

    // Create threads for each planet to simulate their orbits
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (pthread_create(&threads[i], NULL, simulate_orbit, (void *)&planets[i]) != 0) {
            fprintf(stderr, "Error creating thread for %s\n", planets[i].name);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Simulation finished.\n");
    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIME_STEP 0.1 // In seconds
#define SIMULATION_TIME 10 // Total simulation time in seconds

typedef struct {
    char *name;
    double distance; // Distance from the Sun in AU (Astronomical Units)
    double angle; // Current angle in degrees
    double speed; // Orbital speed in degrees per second
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.39, 0.0, 4.74},
    {"Venus", 0.72, 0.0, 1.98},
    {"Earth", 1.0, 0.0, 1.0},
    {"Mars", 1.52, 0.0, 0.53},
    {"Jupiter", 5.2, 0.0, 0.08},
    {"Saturn", 9.58, 0.0, 0.03},
    {"Uranus", 19.22, 0.0, 0.01},
    {"Neptune", 30.07, 0.0, 0.006}
};

void* simulate_orbit(void *arg) {
    Planet *planet = (Planet *)arg;
    double radians;
    
    for (double t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        planet->angle += planet->speed * TIME_STEP;
        if (planet->angle >= 360.0) {
            planet->angle -= 360.0; // Reset angle to keep it within 0-360 degrees
        }

        radians = planet->angle * (M_PI / 180.0); // Convert degrees to radians
        double x = planet->distance * cos(radians);
        double y = planet->distance * sin(radians);
        
        printf("%s: Position (X: %.2f AU, Y: %.2f AU) at time %.1f seconds\n", 
               planet->name, x, y, t);
        
        // Sleep for a time step to control the simulation speed
        usleep(TIME_STEP * 1000000); // Convert seconds to microseconds
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_PLANETS];
    
    // Create threads for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (pthread_create(&threads[i], NULL, simulate_orbit, (void *)&planets[i]) != 0) {
            fprintf(stderr, "Error creating thread for %s\n", planets[i].name);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Simulation complete!\n");
    return 0;
}
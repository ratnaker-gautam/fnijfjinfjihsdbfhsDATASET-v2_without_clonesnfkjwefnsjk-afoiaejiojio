//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SIMULATION_TIME 20 // in seconds

// Define a structure for a planet
typedef struct {
    char name[20];
    double distance;       // Distance from the Sun (arbitrary units)
    double speed;         // Orbital speed (radians per second)
    double angle;         // Current angle in its orbit
} Planet;

Planet planets[NUM_PLANETS];

// Function to simulate the orbit of a planet
void *simulate_orbit(void *arg) {
    Planet *planet = (Planet *)arg;

    for (int time = 0; time < SIMULATION_TIME; time++) {
        // Update the angle of the planet based on its speed
        planet->angle += planet->speed;

        // Ensure the angle remains between 0 and 2*PI
        if (planet->angle > 2 * M_PI) {
            planet->angle -= 2 * M_PI;
        }

        // Print the planet's position
        printf("%s is at distance %.2f at angle %.2f radians\n", 
                planet->name, 
                planet->distance, 
                planet->angle);

        // Wait for a short period to simulate time passing
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_PLANETS];

    // Initialize the planets
    sprintf(planets[0].name, "Mercury"); planets[0].distance = 0.39; planets[0].speed = 0.24; planets[0].angle = 0;
    sprintf(planets[1].name, "Venus"); planets[1].distance = 0.72; planets[1].speed = 0.615; planets[1].angle = 0;
    sprintf(planets[2].name, "Earth"); planets[2].distance = 1.0; planets[2].speed = 1.0; planets[2].angle = 0;
    sprintf(planets[3].name, "Mars"); planets[3].distance = 1.52; planets[3].speed = 0.524; planets[3].angle = 0;
    sprintf(planets[4].name, "Jupiter"); planets[4].distance = 5.2; planets[4].speed = 0.083; planets[4].angle = 0;
    sprintf(planets[5].name, "Saturn"); planets[5].distance = 9.58; planets[5].speed = 0.034; planets[5].angle = 0;
    sprintf(planets[6].name, "Uranus"); planets[6].distance = 19.22; planets[6].speed = 0.012; planets[6].angle = 0;
    sprintf(planets[7].name, "Neptune"); planets[7].distance = 30.05; planets[7].speed = 0.006; planets[7].angle = 0;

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

    return 0;
}
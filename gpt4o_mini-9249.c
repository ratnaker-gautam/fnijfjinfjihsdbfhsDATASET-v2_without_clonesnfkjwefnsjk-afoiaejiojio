//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SIMULATION_TIME 300 // In seconds

typedef struct {
    const char* name;
    double distance; // Distance from the Sun
    double speed;    // Orbital speed
    double angle;    // Current angle of orbit
    pthread_t thread; // Thread for each planet
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.39, 4.74, 0.0},
    {"Venus", 0.72, 3.50, 0.0},
    {"Earth", 1.0, 2.98, 0.0},
    {"Mars", 1.52, 2.41, 0.0},
    {"Jupiter", 5.2, 1.31, 0.0},
    {"Saturn", 9.58, 0.97, 0.0},
    {"Uranus", 19.22, 0.68, 0.0},
    {"Neptune", 30.05, 0.54, 0.0}
};

void* orbit(void* arg) {
    Planet* planet = (Planet*)arg;
    
    for (int t = 0; t < SIMULATION_TIME; t++) {
        planet->angle += (planet->speed / 100.0); // Update angle based on speed
        if (planet->angle >= 2 * M_PI) {
            planet->angle -= 2 * M_PI; // Keep angle within 0 to 2π
        }
        
        // Simulating sleep to represent time passing
        sleep(1);
    }

    return NULL;
}

void print_positions() {
    printf("Planetary Positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle); // X Coordinate
        double y = planets[i].distance * sin(planets[i].angle); // Y Coordinate
        printf("%s: (%.2f, %.2f)\n", planets[i].name, x, y);
    }
}

int main() {
    // Start threads for each planet's orbit
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_create(&planets[i].thread, NULL, orbit, (void*)&planets[i]);
    }

    // Simulate for a defined period
    sleep(SIMULATION_TIME);

    // Terminate planet threads
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_join(planets[i].thread, NULL);
    }

    // Print the final positions after the simulation completes
    print_positions();

    return 0;
}
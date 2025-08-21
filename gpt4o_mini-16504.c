//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double distance; // Distance from the sun in astronomical units (AU)
    double speed;    // Orbital speed in radians per year
    double angle;    // Current angle in radians
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.387, 4.74, 0.0},
    {"Venus", 0.723, 3.50, 0.0},
    {"Earth", 1.000, 2.99, 0.0},
    {"Mars", 1.524, 2.41, 0.0},
    {"Jupiter", 5.204, 1.31, 0.0},
    {"Saturn", 9.582, 0.97, 0.0},
    {"Uranus", 19.22, 0.68, 0.0},
    {"Neptune", 30.05, 0.54, 0.0}
};

void *simulate_orbit(void *arg) {
    Planet *planet = (Planet *)arg;
    int years = 20; // Simulate for 20 years

    for (int i = 0; i < years; i++) {
        planet->angle += planet->speed; // Update angle based on speed
        if (planet->angle >= 2 * PI) {
            planet->angle -= 2 * PI; // Keep it within 0 to 2π
        }
        
        // Sleep for a second to simulate real-time update
        sleep(1);
        printf("%s is at angle %f radians\n", planet->name, planet->angle);
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_PLANETS];

    // Start a thread for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Starting simulation for %s\n", planets[i].name);
        pthread_create(&threads[i], NULL, simulate_orbit, (void *)&planets[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Simulation finished for all planets.\n");
    return 0;
}
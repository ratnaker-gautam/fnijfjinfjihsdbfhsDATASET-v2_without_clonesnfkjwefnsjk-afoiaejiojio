//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PLANETS 8

// Structure to represent a planet
typedef struct {
    char name[20];
    double distance_from_sun; // in million km
    double speed;              // in km/s
    double orbital_period;     // in Earth days
    double current_position;   // in degrees
} Planet;

// Global array of planets
Planet solar_system[NUM_PLANETS];

// Function to simulate the orbit of a planet
void *orbit(void *arg) {
    Planet *planet = (Planet *)arg;
    
    while (1) {
        planet->current_position += planet->speed * (1.0 / (24 * 3600)) * (360.0 / (planet->orbital_period * 86400));
        
        // Keep position within [0, 360)
        if (planet->current_position >= 360.0) {
            planet->current_position -= 360.0;
        }

        // Print the planet's current position
        printf("%s is at %.2f degrees from the sun\n", planet->name, planet->current_position);
        fflush(stdout);
        
        // Sleep for a while to simulate time passage
        usleep(500000); // 0.5 seconds
    }
    return NULL;
}

int main() {
    // Initialize the planets
    snprintf(solar_system[0].name, sizeof(solar_system[0].name), "Mercury");
    solar_system[0].distance_from_sun = 57.91; // million km
    solar_system[0].speed = 47.87;               // km/s
    solar_system[0].orbital_period = 88.0;       // Earth days
    solar_system[0].current_position = 0.0;

    snprintf(solar_system[1].name, sizeof(solar_system[1].name), "Venus");
    solar_system[1].distance_from_sun = 108.21; // million km
    solar_system[1].speed = 35.02;               // km/s
    solar_system[1].orbital_period = 224.7;      // Earth days
    solar_system[1].current_position = 0.0;

    snprintf(solar_system[2].name, sizeof(solar_system[2].name), "Earth");
    solar_system[2].distance_from_sun = 149.60; // million km
    solar_system[2].speed = 29.78;               // km/s
    solar_system[2].orbital_period = 365.25;     // Earth days
    solar_system[2].current_position = 0.0;

    snprintf(solar_system[3].name, sizeof(solar_system[3].name), "Mars");
    solar_system[3].distance_from_sun = 227.92; // million km
    solar_system[3].speed = 24.077;              // km/s
    solar_system[3].orbital_period = 687.0;      // Earth days
    solar_system[3].current_position = 0.0;

    snprintf(solar_system[4].name, sizeof(solar_system[4].name), "Jupiter");
    solar_system[4].distance_from_sun = 778.57; // million km
    solar_system[4].speed = 13.07;               // km/s
    solar_system[4].orbital_period = 4331.57;    // Earth days
    solar_system[4].current_position = 0.0;

    snprintf(solar_system[5].name, sizeof(solar_system[5].name), "Saturn");
    solar_system[5].distance_from_sun = 1433.5; // million km
    solar_system[5].speed = 9.69;                // km/s
    solar_system[5].orbital_period = 10759.22;   // Earth days
    solar_system[5].current_position = 0.0;

    snprintf(solar_system[6].name, sizeof(solar_system[6].name), "Uranus");
    solar_system[6].distance_from_sun = 2872.5; // million km
    solar_system[6].speed = 6.81;                // km/s
    solar_system[6].orbital_period = 30688.5;    // Earth days
    solar_system[6].current_position = 0.0;

    snprintf(solar_system[7].name, sizeof(solar_system[7].name), "Neptune");
    solar_system[7].distance_from_sun = 4495.1; // million km
    solar_system[7].speed = 5.43;                // km/s
    solar_system[7].orbital_period = 60182.0;   // Earth days
    solar_system[7].current_position = 0.0;

    pthread_t threads[NUM_PLANETS];
    
    // Create threads for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_create(&threads[i], NULL, orbit, (void *)&solar_system[i]);
    }

    // Wait for threads to finish (they never will in this case)
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}
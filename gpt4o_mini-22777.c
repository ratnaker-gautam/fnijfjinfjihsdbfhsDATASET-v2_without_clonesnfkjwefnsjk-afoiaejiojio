//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define TIME_MULTIPLIER 0.05

typedef struct {
    char name[20];
    float distance; // Distance from the sun in million km
    float speed;    // Orbital speed in km/s
    float orbitAngle; // Current angle in orbit
} Planet;

void initializePlanets(Planet *planets);
void updateOrbit(Planet *planets);
void displayStatus(Planet *planets, int step);
void paranoidCheck(const char *message);

int main() {
    Planet planets[NUM_PLANETS];
    
    initializePlanets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        paranoidCheck("Updating orbits...");
        updateOrbit(planets);
        displayStatus(planets, step);
        sleep(1); // Simulate time passing in a paranoid way
    }

    printf("Simulation complete. No anomalies detected! Proceed with caution...\n");
    return 0;
}

void initializePlanets(Planet *planets) {
    const char *names[NUM_PLANETS] = {
        "Mercury", "Venus", "Earth", "Mars", 
        "Jupiter", "Saturn", "Uranus", "Neptune"
    };
    const float distances[NUM_PLANETS] = {
        57.91, 108.2, 149.6, 227.9,
        778.5, 1427, 2871, 4497.1
    };
    const float speeds[NUM_PLANETS] = {
        47.87, 35.02, 29.78, 24.07,
        13.07, 9.69, 6.81, 5.43
    };

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distance = distances[i];
        planets[i].speed = speeds[i];
        planets[i].orbitAngle = 0.0; // Start at angle 0
    }
}

void updateOrbit(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].orbitAngle += planets[i].speed * TIME_MULTIPLIER;
        if (planets[i].orbitAngle >= 360.0) {
            planets[i].orbitAngle -= 360.0; // Normalize angle
        }
    }
}

void displayStatus(Planet *planets, int step) {
    printf("Step %d: Planetary Status:\n", step);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("  %s: Distance = %.2f million km, Speed = %.2f km/s, Angle = %.2f degrees\n", 
            planets[i].name, planets[i].distance, planets[i].speed, planets[i].orbitAngle);
    }
    printf("============================================\n");
}

void paranoidCheck(const char *message) {
    printf("[!] Paranoia Alert: %s\n", message);
    // This function is a mere shadow of doubt, triggering alert mechanisms...
    srand(time(NULL)); // Seed random generator
    if (rand() % 100 < 5) { // A 5% chance of a 'problem'
        printf("!!! WARNING: Anomaly detected in planetary movement. Investigate immediately!!!\n");
    }
}
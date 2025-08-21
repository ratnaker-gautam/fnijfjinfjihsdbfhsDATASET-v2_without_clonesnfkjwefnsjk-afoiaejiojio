//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIME_INTERVAL 1 // in earth days
#define ORBITAL_PERIOD_MULTIPLIER 365 // approximately days in a year

// Define structure to represent a planet
typedef struct {
    char name[20];
    double distanceFromSun; // in million km
    double speed;           // in degrees per day
    double angle;          // current angle in degrees
} Planet;

// Function prototypes
void initializePlanets(Planet planets[]);
void updatePositions(Planet planets[]);
void printPositions(const Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    // Simulation loop
    for (int day = 0; day < 365; day++) { // Run simulation for 1 year
        printf("Day %d:\n", day + 1);
        printPositions(planets);
        updatePositions(planets);
        sleep(1); // Slow down output for observation
    }

    return 0;
}

// Function to initialize the planets with their properties
void initializePlanets(Planet planets[]) {
    // Initialize planets with name, distance from the sun, speed of rotation
    const char *names[NUM_PLANETS] = {
        "Mercury", "Venus", "Earth", "Mars",
        "Jupiter", "Saturn", "Uranus", "Neptune"
    };
    
    double distances[NUM_PLANETS] = {
        57.91, 108.21, 149.6, 227.92,
        778.57, 1433.5, 2872.5, 4495.1
    };
    
    double speeds[NUM_PLANETS] = {
        4.74, 3.50, 1.00, 0.53,
        0.43, 0.34, 0.23, 0.17
    };

    // Initialize each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distanceFromSun = distances[i];
        planets[i].speed = speeds[i];
        planets[i].angle = 0.0; // start at 0 degrees
    }
}

// Function to update the positions of the planets
void updatePositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed * TIME_INTERVAL;

        // Wrap the angle to keep it between 0 and 360 degrees
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

// Function to print the current positions of the planets
void printPositions(const Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distanceFromSun * cos(planets[i].angle * M_PI / 180.0);
        double y = planets[i].distanceFromSun * sin(planets[i].angle * M_PI / 180.0);
        printf("%s -> Distance from Sun: %.2f million km, Angle: %.2f degrees -> Position (%.2f, %.2f)\n",
               planets[i].name, planets[i].distanceFromSun, planets[i].angle, x, y);
    }
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIME_STEP 0.1

typedef struct {
    char name[10];
    double distance; // in million km
    double speed;    // in km/s
    double angle;    // current angle in radians
} Planet;

void update_position(Planet *planet) {
    // Update the angle based on speed and time step
    planet->angle += (planet->speed / planet->distance) * TIME_STEP; 
    if (planet->angle > 2 * M_PI) {
        planet->angle -= 2 * M_PI; // keep angle within 0 to 2*PI
    }
}

void print_positions(Planet *planets) {
    printf("\nCurrent Positions of Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s: (%.2f, %.2f)\n", planets[i].name, x, y);
    }
}

int main() {
    // Initialize planets
    Planet planets[NUM_PLANETS] = {
        {"Mercury", 57.91, 47.87, 0.0},
        {"Venus", 108.21, 35.02, 0.0},
        {"Earth", 149.60, 29.78, 0.0},
        {"Mars", 227.92, 24.07, 0.0},
        {"Jupiter", 778.57, 13.07, 0.0},
        {"Saturn", 1433.5, 9.69, 0.0},
        {"Uranus", 2872.5, 6.81, 0.0},
        {"Neptune", 4497.1, 5.43, 0.0}
    };

    // Simulation loop
    while (1) {
        // Clear the console (works in Linux)
        printf("\033[H\033[J");
        
        // Update each planet's position
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_position(&planets[i]);
        }

        // Print current positions
        print_positions(planets);

        // Sleep for a while to achieve a refreshing simulation
        usleep(500000); // Sleep for 500 milliseconds
    }

    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define SUN_MASS 1.989e30 // kg
#define AU 1.496e11 // Astronomical unit in meters
#define TIME_STEP 3600 // 1 hour in seconds
#define NUM_BODIES 9 // Number of celestial bodies

typedef struct {
    char name[20];
    double mass; // in kg
    double distance; // distance from the sun in meters
    double speed; // speed in m/s
    double position; // current position (angle in radians)
} CelestialBody;

CelestialBody solarSystem[NUM_BODIES] = {
    {"Mercury", 3.285e23, 0.39 * AU, 47.87e3, 0},
    {"Venus", 4.867e24, 0.72 * AU, 35.02e3, 0},
    {"Earth", 5.972e24, AU, 29.78e3, 0},
    {"Mars", 6.39e23, 1.52 * AU, 24.07e3, 0},
    {"Jupiter", 1.898e27, 5.20 * AU, 13.07e3, 0},
    {"Saturn", 5.683e26, 9.58 * AU, 9.69e3, 0},
    {"Uranus", 6.681e25, 19.22 * AU, 6.81e3, 0},
    {"Neptune", 1.024e26, 30.05 * AU, 5.43e3, 0},
    {"Pluto", 1.303e22, 39.48 * AU, 4.74e3, 0}
};

void update_positions(CelestialBody *bodies, int num_bodies, double time) {
    for (int i = 0; i < num_bodies; i++) {
        // Update position based on speed and time
        bodies[i].position += (bodies[i].speed / bodies[i].distance) * time;

        // Normalize the angle to stay within 0 to 2π
        if (bodies[i].position >= 2 * M_PI) {
            bodies[i].position -= 2 * M_PI;
        }
    }
}

void display_positions(CelestialBody *bodies, int num_bodies) {
    printf("\nCurrent positions of celestial bodies:\n");
    printf("-----------------------------------------------------\n");
    printf("%-15s | %-10s | %-10s | %-10s\n", "Name", "Distance (AU)", "Speed (km/h)", "Position (rad)");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < num_bodies; i++) {
        printf("%-15s | %-10.2f | %-10.2f | %-10.2f\n",
               bodies[i].name,
               bodies[i].distance / AU,
               bodies[i].speed / 1000,
               bodies[i].position);
    }
    printf("-----------------------------------------------------\n");
}

int main() {
    printf("Welcome to the Solar System Simulation!\n");
    printf("Press Ctrl+C to exit the simulation...\n");

    while (1) {
        display_positions(solarSystem, NUM_BODIES);
        update_positions(solarSystem, NUM_BODIES, TIME_STEP);
        sleep(1); // Pause for 1 second before the next update
    }

    return 0;
}
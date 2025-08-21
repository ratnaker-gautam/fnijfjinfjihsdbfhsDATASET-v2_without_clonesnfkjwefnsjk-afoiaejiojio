//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SUN_MASS 1.989e30  // in kg
#define AU 1.496e11        // in m (1 Astronomical Unit)
#define G 6.67430e-11      // gravitational constant

typedef struct {
    char name[20];
    double mass;          // in kg
    double distance;      // in meters (from sun)
    double velocity;      // in m/s
    double angle;         // in radians
} Planet;

void initialize_planets(Planet *planets) {
    // Initialize planets properties
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].distance = 0.39 * AU;
    planets[0].velocity = 47.87 * 1000;

    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.867e24;
    planets[1].distance = 0.72 * AU;
    planets[1].velocity = 35.02 * 1000;

    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].distance = AU;
    planets[2].velocity = 29.78 * 1000;

    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.417e23;
    planets[3].distance = 1.52 * AU;
    planets[3].velocity = 24.07 * 1000;

    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].distance = 5.20 * AU;
    planets[4].velocity = 13.07 * 1000;

    strcpy(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].distance = 9.58 * AU;
    planets[5].velocity = 9.69 * 1000;

    strcpy(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].distance = 19.22 * AU;
    planets[6].velocity = 6.81 * 1000;

    strcpy(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].distance = 30.05 * AU;
    planets[7].velocity = 5.43 * 1000;
}

void update_positions(Planet *planets, double time_step) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update the position based on circular motion
        planets[i].angle += (planets[i].velocity / planets[i].distance) * time_step;
        // Ensuring the angle wraps around
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

void display_positions(Planet *planets) {
    printf("\nPositions of the planets:\n");
    printf("--------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s: (x: %.2e m, y: %.2e m)\n", planets[i].name, x, y);
    }
    printf("--------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    double time_step = 60 * 60 * 24; // one day in seconds
    int simulation_days = 10; // Simulate for 10 days

    srand(time(NULL));
    initialize_planets(planets);

    for (int day = 0; day < simulation_days; day++) {
        printf("Day %d Simulation:\n", day + 1);
        display_positions(planets);
        update_positions(planets, time_step);
    }

    printf("Simulation Complete! Experience the cycle of our celestial neighbors.\n");
    return 0;
}
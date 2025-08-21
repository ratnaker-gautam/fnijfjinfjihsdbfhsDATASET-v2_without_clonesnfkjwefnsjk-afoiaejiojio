//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: multivariable
#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <stdlib.h>

#define SUN_MASS 1.989e30  // mass of sun in kg
#define G 6.67430e-11      // gravitational constant
#define TIME_STEP 3600     // 1 hour time step for simulation
#define ORBIT_CYCLES 500   // number of orbits to simulate

typedef struct {
    char name[20];
    double mass;          // mass in kg
    double distance;      // distance from the sun in meters
    double angle;         // current angle in radians
    double speed;         // orbital speed in m/s
} Planet;

void calculate_orbit(Planet *planet) {
    // Update the angle based on the speed and time step
    planet->angle += (planet->speed / planet->distance) * TIME_STEP;
    if (planet->angle > 2 * M_PI) {
        planet->angle -= 2 * M_PI; // Keep angle within [0, 2π]
    }
}

void print_planet_position(const Planet *planet, double time) {
    double x = planet->distance * cos(planet->angle);
    double y = planet->distance * sin(planet->angle);
    printf("%s:\tTime: %.1f hours\tPosition: (%.2f, %.2f) meters\n",
           planet->name, time / 3600.0, x, y);
}

int main() {
    Planet planets[] = {
        {"Mercury", 3.285e23, 5.79e10, 0.0, 47.87e3},
        {"Venus", 4.867e24, 1.082e11, 0.0, 35.02e3},
        {"Earth", 5.972e24, 1.496e11, 0.0, 29.78e3},
        {"Mars", 6.417e23, 2.279e11, 0.0, 24.07e3},
        {"Jupiter", 1.898e27, 7.785e11, 0.0, 13.07e3},
        {"Saturn", 5.683e26, 1.434e12, 0.0, 9.69e3},
        {"Uranus", 8.681e25, 2.871e12, 0.0, 6.81e3},
        {"Neptune", 1.024e26, 4.495e12, 0.0, 5.43e3},
    };

    int num_planets = sizeof(planets) / sizeof(planets[0]);
    double total_time = 0.0;

    for (int i = 0; i < ORBIT_CYCLES; i++) {
        printf("Time elapsed: %.1f hours\n", total_time / 3600.0);
        for (int j = 0; j < num_planets; j++) {
            print_planet_position(&planets[j], total_time);
            calculate_orbit(&planets[j]);
        }
        total_time += TIME_STEP;
        sleep(1); // simulate delay for visual effect (remove for faster execution)
        printf("\n");
    }

    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define NUM_PLANETS 8

typedef struct {
    const char *name;
    double distance;  // distance from the sun in arbitrary units
    double orbital_period;  // orbital period in seconds
    double angle;  // current angle in radians
} Planet;

void update_planet_position(Planet *planet, double time_step) {
    // Update the angle based on the time step and orbital period
    planet->angle += (2 * PI / planet->orbital_period) * time_step;
    // Keep the angle in the range [0, 2*PI]
    if (planet->angle > 2 * PI) {
        planet->angle -= 2 * PI;
    }
}

void print_solar_system(Planet planets[], int num_planets) {
    printf("\n");
    for (int i = 0; i < num_planets; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s: Position (x, y) = (%.2f, %.2f)\n", 
               planets[i].name, 
               x, 
               y);
    }
    printf("\n");
}

int main() {
    // Define the planets in the solar system
    Planet planets[NUM_PLANETS] = {
        {"Mercury", 0.39, 0.241 * 24 * 3600, 0},
        {"Venus", 0.72, 0.615 * 24 * 3600, 0},
        {"Earth", 1.00, 1.00 * 24 * 3600, 0},
        {"Mars", 1.52, 1.881 * 24 * 3600, 0},
        {"Jupiter", 5.20, 11.86 * 24 * 3600, 0},
        {"Saturn", 9.58, 29.46 * 24 * 3600, 0},
        {"Uranus", 19.22, 84.01 * 24 * 3600, 0},
        {"Neptune", 30.05, 164.79 * 24 * 3600, 0}
    };

    double time_step = 60; // 60 seconds per update
    int simulation_time = 10 * 60; // simulate for 10 minutes

    printf("Solar System Simulation\n");
    printf("========================\n");

    for (int t = 0; t < simulation_time; t += time_step) {
        update_planet_position(&planets[0], time_step);
        update_planet_position(&planets[1], time_step);
        update_planet_position(&planets[2], time_step);
        update_planet_position(&planets[3], time_step);
        update_planet_position(&planets[4], time_step);
        update_planet_position(&planets[5], time_step);
        update_planet_position(&planets[6], time_step);
        update_planet_position(&planets[7], time_step);

        print_solar_system(planets, NUM_PLANETS);
        sleep(1); // Delay to make output observable, remove in actual simulation
    }

    printf("End of simulation.\n");
    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>

#define NUM_PLANETS 8
#define TIME_STEP 0.1 // Time step for simulation
#define SUN_MASS 1.989e30 // kg
#define GRAVITY_CONSTANT 6.67430e-11 // m^3 kg^-1 s^-2
#define ORBIT_RADIUS_FACTOR 1.5e11 // Scale factor for demonstration

typedef struct {
    char name[20];
    double mass; // in kg
    double distance; // distance from sun (m)
    double angle; // current position in orbit (radians)
    double velocity; // speed in m/s
    double angle_velocity; // angular velocity (radians/s)
} Planet;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].distance = 0.39 * ORBIT_RADIUS_FACTOR; // Approx in meters
    planets[0].angle = 0;
    planets[0].velocity = 47.87e3; // m/s
    planets[0].angle_velocity = planets[0].velocity / planets[0].distance;

    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.867e24;
    planets[1].distance = 0.72 * ORBIT_RADIUS_FACTOR;
    planets[1].angle = 0;
    planets[1].velocity = 35.02e3;
    planets[1].angle_velocity = planets[1].velocity / planets[1].distance;

    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].distance = 1.0 * ORBIT_RADIUS_FACTOR;
    planets[2].angle = 0;
    planets[2].velocity = 29.78e3;
    planets[2].angle_velocity = planets[2].velocity / planets[2].distance;

    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.417e23;
    planets[3].distance = 1.52 * ORBIT_RADIUS_FACTOR;
    planets[3].angle = 0;
    planets[3].velocity = 24.07e3;
    planets[3].angle_velocity = planets[3].velocity / planets[3].distance;

    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].distance = 5.20 * ORBIT_RADIUS_FACTOR;
    planets[4].angle = 0;
    planets[4].velocity = 13.07e3;
    planets[4].angle_velocity = planets[4].velocity / planets[4].distance;

    strcpy(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].distance = 9.58 * ORBIT_RADIUS_FACTOR;
    planets[5].angle = 0;
    planets[5].velocity = 9.69e3;
    planets[5].angle_velocity = planets[5].velocity / planets[5].distance;

    strcpy(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].distance = 19.22 * ORBIT_RADIUS_FACTOR;
    planets[6].angle = 0;
    planets[6].velocity = 6.81e3;
    planets[6].angle_velocity = planets[6].velocity / planets[6].distance;

    strcpy(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].distance = 30.05 * ORBIT_RADIUS_FACTOR;
    planets[7].angle = 0;
    planets[7].velocity = 5.43e3;
    planets[7].angle_velocity = planets[7].velocity / planets[7].distance;
}

void update_orbit(Planet* planet) {
    planet->angle += planet->angle_velocity * TIME_STEP; // Update angle
    if (planet->angle > 2 * M_PI) {
        planet->angle -= 2 * M_PI; // Keep angle within range
    }
}

void print_position(const Planet* planet) {
    double x = planet->distance * cos(planet->angle);
    double y = planet->distance * sin(planet->angle);
    printf("%s - Distance from Sun: %.2f m, Position: (%.2f, %.2f)\n", 
            planet->name,
            planet->distance,
            x,
            y);
}

void simulate_solar_system() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    printf("Simulating Solar System:\n");
    for (int i = 0; i < 100; i++) { // Simulate for 100 time steps
        printf("\nTime Step: %d\n", i);
        for (int j = 0; j < NUM_PLANETS; j++) {
            update_orbit(&planets[j]);
            print_position(&planets[j]);
        }
        usleep(500000); // Sleep for half a second
    }
}

int main() {
    simulate_solar_system();
    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8
#define AU_TO_KM 149597871.0 // 1 astronomical unit in kilometers
#define SIMULATION_DAYS 365 * 10 // simulate for 10 years
#define GRAVITY_CONSTANT 6.67430e-11

typedef struct {
    char name[20];
    double mass; // in kg
    double distance; // from sun in AU
    double velocity; // velocity in km/s
    double angle; // angle in radians
} Planet;

void initialize_planets(Planet planets[]);
void simulate_orbit(Planet planets[], double time_delta);
double calculate_gravitational_force(double mass1, double mass2, double distance);
void print_planet_status(Planet planets[], int time_step);

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int day = 0; day < SIMULATION_DAYS; day++) {
        double time_delta = 86400; // seconds in one day
        simulate_orbit(planets, time_delta);
        print_planet_status(planets, day);
    }

    return 0;
}

void initialize_planets(Planet planets[]) {
    // Define planets with mass (kg), distance from sun (AU) and velocity (km/s)
    const char *names[NUM_PLANETS] = {"Mercury", "Venus", "Earth", "Mars", 
                                       "Jupiter", "Saturn", "Uranus", "Neptune"};
    const double masses[NUM_PLANETS] = {3.285e23, 4.867e24, 5.972e24, 6.417e23, 
                                         1.898e27, 5.683e26, 8.681e25, 1.024e26};
    const double distances[NUM_PLANETS] = {0.39, 0.72, 1.00, 1.52, 
                                             5.20, 9.58, 19.22, 30.05}; // in AU
    const double velocities[NUM_PLANETS] = {47.87, 35.02, 29.78, 24.07, 
                                              13.07, 9.69, 6.81, 5.43}; // in km/s

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].mass = masses[i];
        planets[i].distance = distances[i];
        planets[i].velocity = velocities[i];
        planets[i].angle = 0.0; // start angle for orbit
    }
}

void simulate_orbit(Planet planets[], double time_delta) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate the new angle based on velocity
        planets[i].angle += (planets[i].velocity / AU_TO_KM) * (time_delta / (2 * M_PI * planets[i].distance)) * (3600); // radians to degrees
        // Wrap the angle to stay in [0, 2π]
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

double calculate_gravitational_force(double mass1, double mass2, double distance) {
    return (GRAVITY_CONSTANT * mass1 * mass2) / (distance * distance);
}

void print_planet_status(Planet planets[], int time_step) {
    printf("Day %d:\n", time_step + 1);
    for (int i = 0; i < NUM_PLANETS; i++) {
        double position_x = planets[i].distance * cos(planets[i].angle);
        double position_y = planets[i].distance * sin(planets[i].angle);
        printf("  %s: Position (x: %.2f AU, y: %.2f AU), Velocity: %.2f km/s\n", 
                planets[i].name, position_x, position_y, planets[i].velocity);
    }
    printf("\n");
}
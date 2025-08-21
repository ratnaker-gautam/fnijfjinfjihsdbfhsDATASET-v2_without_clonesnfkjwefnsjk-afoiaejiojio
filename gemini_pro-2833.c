//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct {
    double mass;              // in Earth masses
    double semi_major_axis;    // in AU
    double eccentricity;       // dimensionless
    double inclination;       // in degrees
    double longitude;         // in degrees
    double argument;          // in degrees
    double true_anomaly;       // in degrees
} planet_t;

typedef struct {
    double mass;              // in solar masses
    double rotational_period; // in days
} star_t;

void calculate_positions(planet_t *planets, star_t *star, double time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].longitude += planets[i].true_anomaly * time;
        planets[i].longitude = fmod(planets[i].longitude, 360);
    }
}

void calculate_velocities(planet_t *planets, star_t *star, double time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].true_anomaly = 2 * atan(sqrt((1 + planets[i].eccentricity) / (1 - planets[i].eccentricity)) * tan(planets[i].true_anomaly / 2));
    }
}

int main() {
    planet_t planets[] = {
        {1.0, 0.387, 0.206, 0.0, 0.0, 0.0, 0.0},
        {0.107, 0.723, 0.007, 0.0, 0.0, 0.0, 0.0},
        {0.01, 1.000, 0.017, 0.0, 0.0, 0.0, 0.0},
        {0.003, 1.524, 0.093, 0.0, 0.0, 0.0, 0.0},
        {0.095, 5.203, 0.048, 0.0, 0.0, 0.0, 0.0},
        {0.009, 9.549, 0.056, 0.0, 0.0, 0.0, 0.0},
        {0.027, 19.218, 0.048, 0.0, 0.0, 0.0, 0.0},
        {0.015, 30.110, 0.050, 0.0, 0.0, 0.0, 0.0}
    };

    star_t star = {1.0, 27.3};

    double time = 0.0;
    double dt = 0.01;

    while (time < 10000.0) {
        calculate_positions(planets, &star, dt);
        calculate_velocities(planets, &star, dt);
        time += dt;
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: longitude = %.2f degrees, true anomaly = %.2f degrees\n", i + 1, planets[i].longitude, planets[i].true_anomaly);
    }

    return 0;
}
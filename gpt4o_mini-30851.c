//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // for sleep function

#define NUM_PLANETS 8
#define SIMULATION_DAYS 365
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double distance_from_sun; // in millions of km
    double orb_period; // in Earth days
    double angle; // Current angle in radians
} Planet;

void initialize_planets(Planet *planets) {
    // init planets with their distance from sun and orbital period
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 57.91;
    planets[0].orb_period = 88;
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 108.2;
    planets[1].orb_period = 225;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 149.6;
    planets[2].orb_period = 365;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 227.9;
    planets[3].orb_period = 687;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 778.5;
    planets[4].orb_period = 4331;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 1434;
    planets[5].orb_period = 10747;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 2871;
    planets[6].orb_period = 30689;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 4497.1;
    planets[7].orb_period = 60190;
    planets[7].angle = 0.0;
}

void update_orbit(Planet *planet, double days_passed) {
    double angle_change = (2 * PI / planet->orb_period) * days_passed;
    planet->angle += angle_change;
    if (planet->angle >= 2 * PI) {
        planet->angle -= 2 * PI;
    }
}

void print_solar_system(Planet *planets, int day) {
    printf("Day %d:\n", day);
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance_from_sun * cos(planets[i].angle);
        double y = planets[i].distance_from_sun * sin(planets[i].angle);
        printf("%s: (%.2f, %.2f) million km from the Sun\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int day = 0; day < SIMULATION_DAYS; day++) {
        print_solar_system(planets, day);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_orbit(&planets[i], 1); // update each planet's position
        }
        sleep(1); // Pause for 1 second
    }

    return 0;
}
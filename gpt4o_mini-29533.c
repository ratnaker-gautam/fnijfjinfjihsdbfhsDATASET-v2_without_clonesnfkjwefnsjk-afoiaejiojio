//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PLANETS 8
#define SIM_DAYS 365

typedef struct {
    char name[20];
    float distance; // in million km
    float orbit_speed; // in km/s
    float angle; // current angle in degrees
} Planet;

void init_planets(Planet *planets) {
    char *names[PLANETS] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    float distances[PLANETS] = {57.91, 108.2, 149.6, 227.9, 778.5, 1427, 2871, 4497.1}; // in million km
    float speeds[PLANETS] = {47.87, 35.02, 29.78, 24.07, 13.07, 9.69, 6.81, 5.43}; // in km/s

    for (int i = 0; i < PLANETS; i++) {
        snprintf(planets[i].name, 20, "%s", names[i]);
        planets[i].distance = distances[i];
        planets[i].orbit_speed = speeds[i];
        planets[i].angle = 0.0;
    }
}

void update_positions(Planet *planets, int days) {
    for (int i = 0; i < PLANETS; i++) {
        planets[i].angle += (planets[i].orbit_speed * days * 86400 / planets[i].distance) * (180 / M_PI); // convert to degrees
        planets[i].angle = fmod(planets[i].angle, 360.0); // wrap around at 360°
    }
}

void print_solar_system(const Planet *planets) {
    printf("------ Solar System Simulation ------\n");
    for (int i = 0; i < PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("  Distance from Sun: %.2f million km\n", planets[i].distance);
        printf("  Orbit Speed: %.2f km/s\n", planets[i].orbit_speed);
        printf("  Current Angle: %.2f degrees\n\n", planets[i].angle);
    }
}

void simulate_one_year(Planet *planets) {
    for (int day = 1; day <= SIM_DAYS; day++) {
        update_positions(planets, day);
        if (day % 30 == 0) {
            printf("Day %d:\n", day);
            print_solar_system(planets);
        }
    }
}

int main() {
    Planet planets[PLANETS];
    init_planets(planets);
    printf("Initializing the Solar System...\n");
    
    simulate_one_year(planets);
    
    printf("Simulation complete!\n");
    return 0;
}
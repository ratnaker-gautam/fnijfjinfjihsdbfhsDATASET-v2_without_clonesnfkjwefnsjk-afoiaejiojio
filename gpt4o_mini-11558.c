//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define ORBIT_RADIUS_FACTOR 20
#define PI 3.14159265359

typedef struct {
    char name[20];
    float distance_from_sun; // distance in arbitrary units
    float angle; // current angle (in radians)
    float speed; // angular speed (in radians)
} Planet;

void initialize_planet(Planet *planet, const char *name, float distance, float speed) {
    snprintf(planet->name, sizeof(planet->name), "%s", name);
    planet->distance_from_sun = distance;
    planet->angle = 0.0;
    planet->speed = speed;
}

void update_planet_position(Planet *planet) {
    planet->angle += planet->speed;
    if (planet->angle >= 2 * PI) {
        planet->angle -= 2 * PI; // Keep angle within 0 to 2π
    }
}

void display_solar_system(Planet planets[], int number_of_planets) {
    system("clear"); // Clear the console
    printf("\n\nSolar System Simulation\n");
    for (int i = 0; i < number_of_planets; i++) {
        float x = planets[i].distance_from_sun * ORBIT_RADIUS_FACTOR * cos(planets[i].angle);
        float y = planets[i].distance_from_sun * ORBIT_RADIUS_FACTOR * sin(planets[i].angle);
        printf("Planet %s is at (%.2f, %.2f)\n", planets[i].name, x, y);
    }
    printf("\nPress Ctrl+C to exit...\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planet(&planets[0], "Mercury", 0.39, 0.05);
    initialize_planet(&planets[1], "Venus", 0.72, 0.035);
    initialize_planet(&planets[2], "Earth", 1.00, 0.02);
    initialize_planet(&planets[3], "Mars", 1.52, 0.015);
    initialize_planet(&planets[4], "Jupiter", 5.20, 0.008);
    initialize_planet(&planets[5], "Saturn", 9.58, 0.005);
    initialize_planet(&planets[6], "Uranus", 19.22, 0.003);
    initialize_planet(&planets[7], "Neptune", 30.07, 0.002);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_planet_position(&planets[i]);
        }
        display_solar_system(planets, NUM_PLANETS);
        usleep(500000); // Pause for 0.5 seconds
    }

    return 0;
}
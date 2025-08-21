//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define PI 3.14159265

typedef struct {
    char name[20];
    float distance_from_sun; // in millions of kilometers
    float orbital_radius; // in millions of kilometers
    float speed; // in degrees per day
    float current_angle; // angle in degrees
} Planet;

void initialize_planets(Planet *planets);
void update_orbit(Planet *planets);
void display_solar_system(Planet *planets);
void simulate(int steps, Planet *planets);

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    simulate(SIMULATION_STEPS, planets);
    return 0;
}

void initialize_planets(Planet *planets) {
    // Assigning planets data
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance_from_sun = 57.91; // distance
    planets[0].speed = 4.74;  // speed in degrees per day
   
    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance_from_sun = 108.21;
    planets[1].speed = 1.97;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance_from_sun = 149.6;
    planets[2].speed = 1.00;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance_from_sun = 227.92;
    planets[3].speed = 0.53;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance_from_sun = 778.57;
    planets[4].speed = 0.084;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance_from_sun = 1433.5;
    planets[5].speed = 0.034;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance_from_sun = 2872.5;
    planets[6].speed = 0.014;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance_from_sun = 4495.1;
    planets[7].speed = 0.006;
    
    // Set initial angles to 0
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].current_angle = 0.0;
    }
}

void update_orbit(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].current_angle += planets[i].speed;
        if (planets[i].current_angle >= 360.0) {
            planets[i].current_angle -= 360.0;
        }
    }
}

void display_solar_system(Planet *planets) {
    printf("\nCurrent Position of the Solar System's Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        float angle_rad = planets[i].current_angle * (PI / 180.0);
        float x = planets[i].distance_from_sun * cos(angle_rad);
        float y = planets[i].distance_from_sun * sin(angle_rad);
        printf("%s: Position (%.2f, %.2f) [Distance from Sun: %.2f million km]\n",
               planets[i].name, x, y, planets[i].distance_from_sun);
    }
}

void simulate(int steps, Planet *planets) {
    for (int step = 0; step < steps; step++) {
        printf("Simulation Step %d:\n", step + 1);
        update_orbit(planets);
        display_solar_system(planets);
        sleep(1); // Delay for visibility
    }
    printf("Simulation Finished!\n");
}
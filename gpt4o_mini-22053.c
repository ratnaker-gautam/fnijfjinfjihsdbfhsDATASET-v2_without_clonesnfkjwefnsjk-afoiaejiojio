//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define ORBIT_RADIUS_INCREMENT 2.0
#define PI 3.14159265

typedef struct {
    char name[15];
    float orbit_radius; // in arbitrary units
    float speed;        // in arbitrary units per second
    float angle;        // current angle in orbit
} Planet;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].orbit_radius = 1.0;
    planets[0].speed = 4.74;

    strcpy(planets[1].name, "Venus");
    planets[1].orbit_radius = 2.0;
    planets[1].speed = 3.50;

    strcpy(planets[2].name, "Earth");
    planets[2].orbit_radius = 3.0;
    planets[2].speed = 2.98;

    strcpy(planets[3].name, "Mars");
    planets[3].orbit_radius = 4.0;
    planets[3].speed = 2.41;

    strcpy(planets[4].name, "Jupiter");
    planets[4].orbit_radius = 5.0;
    planets[4].speed = 1.31;

    strcpy(planets[5].name, "Saturn");
    planets[5].orbit_radius = 6.0;
    planets[5].speed = 0.97;

    strcpy(planets[6].name, "Uranus");
    planets[6].orbit_radius = 7.0;
    planets[6].speed = 0.68;

    strcpy(planets[7].name, "Neptune");
    planets[7].orbit_radius = 8.0;
    planets[7].speed = 0.54;
}

void update_planet_angle(Planet *planet, float time_step) {
    planet->angle += planet->speed * time_step;
    if (planet->angle >= 360.0) {
        planet->angle -= 360.0; // Keep angle in [0, 360]
    }
}

void print_solar_system(Planet planets[]) {
    printf("\nThe Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("   %s: Orbit Radius: %.2f, Current Angle: %.2f\n", 
               planets[i].name, planets[i].orbit_radius, planets[i].angle);
    }
}

void simulate_solar_system(float time_step, int iterations) {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    for (int i = 0; i < iterations; i++) {
        printf("\033[H\033[J"); // Clear the terminal
        print_solar_system(planets);
        
        for (int j = 0; j < NUM_PLANETS; j++) {
            update_planet_angle(&planets[j], time_step);
        }

        usleep(100000); // Sleep for 0.1 second
    }
}

int main() {
    printf("Welcome to the Solar System Simulator!\n");
    float time_step = 0.1; // Seconds per update
    int iterations = 100; // Number of updates to simulate

    simulate_solar_system(time_step, iterations);
    
    printf("Thanks for watching our Solar System in action!\n");
    
    return 0;
}
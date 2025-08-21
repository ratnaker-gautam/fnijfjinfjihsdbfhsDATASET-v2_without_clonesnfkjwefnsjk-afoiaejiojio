//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 3
#define ORBIT_RADIUS_SCALE 10
#define STEPS 100

typedef struct {
    char name[10];
    double distance_from_sun; // in arbitrary units
    double orbit_radius; // calculated from distance
    double angle; // current angle in the orbit
    double speed; // angular speed
} Planet;

void initialize_planet(Planet *planet, const char *name, double distance, double speed) {
    snprintf(planet->name, sizeof(planet->name), "%s", name);
    planet->distance_from_sun = distance;
    planet->orbit_radius = distance * ORBIT_RADIUS_SCALE;
    planet->angle = 0.0;
    planet->speed = speed;
}

void update_planet(Planet *planet) {
    planet->angle += planet->speed;
    if (planet->angle >= 360.0) {
        planet->angle -= 360.0;
    }
}

void draw_space(Planet *planets) {
    printf("\033[H\033[J"); // Clear the terminal
    printf("Solar System Simulation:\n\n");
    printf("  +\n");
    printf("      * Sun *\n");
    printf("      +\n");
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].orbit_radius * cos(planets[i].angle * M_PI / 180);
        double y = planets[i].orbit_radius * sin(planets[i].angle * M_PI / 180);
        printf("  %s at (%5.2f, %5.2f)\n", planets[i].name, x, y);
    }
    printf("\nPress Ctrl+C to exit\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    
    initialize_planet(&planets[0], "Mercury", 0.39, 4.74);
    initialize_planet(&planets[1], "Venus", 0.72, 3.50);
    initialize_planet(&planets[2], "Earth", 1.00, 2.98);
    initialize_planet(&planets[3], "Mars", 1.52, 2.41);
    initialize_planet(&planets[4], "Jupiter", 5.20, 1.31);
    initialize_planet(&planets[5], "Saturn", 9.58, 0.91);
    initialize_planet(&planets[6], "Uranus", 19.22, 0.68);
    initialize_planet(&planets[7], "Neptune", 30.05, 0.54);
    
    for (int step = 0; step < STEPS; step++) {
        draw_space(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_planet(&planets[i]);
        }
        usleep(100000); // Sleep for 100 milliseconds
    }
    
    return 0;
}
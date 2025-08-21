//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: synchronous
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define DAYS_TO_SIMULATE 365
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double distance_from_sun; // in millions of km
    double orbital_period; // in days
    double angle; // in degrees
    double speed; // in degrees per day
} Planet;

void initialize_planets(Planet planets[]) {
    // Initializing planets with their respective properties
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance_from_sun = 57.91; 
    planets[0].orbital_period = 88; 
    planets[0].angle = 0; 
    planets[0].speed = 360 / planets[0].orbital_period; 

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance_from_sun = 108.21; 
    planets[1].orbital_period = 225; 
    planets[1].angle = 0; 
    planets[1].speed = 360 / planets[1].orbital_period; 

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance_from_sun = 149.60; 
    planets[2].orbital_period = 365; 
    planets[2].angle = 0; 
    planets[2].speed = 360 / planets[2].orbital_period; 

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance_from_sun = 227.92; 
    planets[3].orbital_period = 687; 
    planets[3].angle = 0; 
    planets[3].speed = 360 / planets[3].orbital_period; 

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance_from_sun = 778.57; 
    planets[4].orbital_period = 4333; 
    planets[4].angle = 0; 
    planets[4].speed = 360 / planets[4].orbital_period; 

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance_from_sun = 1433.5; 
    planets[5].orbital_period = 10759; 
    planets[5].angle = 0; 
    planets[5].speed = 360 / planets[5].orbital_period; 

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance_from_sun = 2872.5; 
    planets[6].orbital_period = 30687; 
    planets[6].angle = 0; 
    planets[6].speed = 360 / planets[6].orbital_period; 

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance_from_sun = 4495.1; 
    planets[7].orbital_period = 60200; 
    planets[7].angle = 0; 
    planets[7].speed = 360 / planets[7].orbital_period; 
}

void update_planets(Planet planets[], int days) {
    for (int day = 0; day < days; day++) {
        printf("Day %d:\n", day + 1);
        for (int i = 0; i < NUM_PLANETS; i++) {
            planets[i].angle += planets[i].speed;
            if (planets[i].angle >= 360) {
                planets[i].angle -= 360;
            }

            double radian_angle = planets[i].angle * (PI / 180); // Convert to radians
            double x_position = planets[i].distance_from_sun * cos(radian_angle);
            double y_position = planets[i].distance_from_sun * sin(radian_angle);

            printf("  %s: Position (%.2f, %.2f) million km\n", planets[i].name, x_position, y_position);
        }
        sleep(1); // Pause for 1 second between days
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    update_planets(planets, DAYS_TO_SIMULATE);
    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8

typedef struct {
    char name[20];
    float distance_from_sun; // in millions of km
    float orbit_period; // in Earth days
    float orbit_angle; // in degrees
} Planet;

void initialize_planets(Planet planets[]) {
    // Exciting initialization of all the planets in our solar system!
    sprintf(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 57.9; // in millions of km
    planets[0].orbit_period = 88.0; // Earth days
    planets[0].orbit_angle = 0.0; 

    sprintf(planets[1].name, "Venus");
    planets[1].distance_from_sun = 108.2; // in millions of km
    planets[1].orbit_period = 224.7; // Earth days
    planets[1].orbit_angle = 0.0;

    sprintf(planets[2].name, "Earth");
    planets[2].distance_from_sun = 149.6; // in millions of km
    planets[2].orbit_period = 365.25; // Earth days
    planets[2].orbit_angle = 0.0;

    sprintf(planets[3].name, "Mars");
    planets[3].distance_from_sun = 227.9; // in millions of km
    planets[3].orbit_period = 687.0; // Earth days
    planets[3].orbit_angle = 0.0;

    sprintf(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 778.5; // in millions of km
    planets[4].orbit_period = 4331.0; // Earth days
    planets[4].orbit_angle = 0.0;

    sprintf(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 1427.0; // in millions of km
    planets[5].orbit_period = 10747.0; // Earth days
    planets[5].orbit_angle = 0.0;

    sprintf(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 2871.0; // in millions of km
    planets[6].orbit_period = 30589.0; // Earth days
    planets[6].orbit_angle = 0.0;

    sprintf(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 4497.1; // in millions of km
    planets[7].orbit_period = 59800.0; // Earth days
    planets[7].orbit_angle = 0.0;
}

void update_orbit(Planet *planet, float time_increment) {
    planet->orbit_angle += (360.0 / planet->orbit_period) * time_increment;
    if (planet->orbit_angle >= 360.0) {
        planet->orbit_angle -= 360.0;
    }
}

void display_solar_system(Planet planets[]) {
    printf("🚀 Welcome to the Amazing Solar System Simulation! 🌌\n\n");
    printf("Here are the glorious planets revolving around the Sun:\n\n");
    for(int i = 0; i < NUM_PLANETS; i++) {
        printf("🌍 Planet: %s\n", planets[i].name);
        printf("   Distance from Sun: %.1f million km\n", planets[i].distance_from_sun);
        printf("   Orbital Period: %.2f Earth days\n", planets[i].orbit_period);
        printf("   Current Orbit Angle: %.2f degrees\n\n", planets[i].orbit_angle);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    float time_increment = 0.05; // Simulating days

    // Let's go on! The simulation begins!
    while (1) {
        system("clear"); // Clear the terminal for the next frame
        display_solar_system(planets);
        
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_orbit(&planets[i], time_increment);
        }

        usleep(100000); // Sleep for a short time to slow down the simulation
    }

    return 0;
}
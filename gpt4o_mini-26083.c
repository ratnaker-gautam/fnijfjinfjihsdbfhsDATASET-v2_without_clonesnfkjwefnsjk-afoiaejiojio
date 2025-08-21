//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIME_STEP 1 // Time step for the simulation in seconds

typedef struct {
    char name[20];
    double distance_from_sun; // in million kilometers
    double orbital_velocity;   // in kilometers per second
    double angle;              // current angle in orbit (in radians)
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with fictional values
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 57.91;   // Mercury
    planets[0].orbital_velocity = 47.87;     // km/s
    planets[0].angle = 0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 108.21;   // Venus
    planets[1].orbital_velocity = 35.02;      // km/s
    planets[1].angle = 0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 149.60;    // Earth
    planets[2].orbital_velocity = 29.78;       // km/s
    planets[2].angle = 0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 227.92;    // Mars
    planets[3].orbital_velocity = 24.07;       // km/s
    planets[3].angle = 0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 778.57;    // Jupiter
    planets[4].orbital_velocity = 13.07;       // km/s
    planets[4].angle = 0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 1433.53;   // Saturn
    planets[5].orbital_velocity = 9.69;        // km/s
    planets[5].angle = 0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 2872.46;   // Uranus
    planets[6].orbital_velocity = 6.81;        // km/s
    planets[6].angle = 0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 4495.06;   // Neptune
    planets[7].orbital_velocity = 5.43;        // km/s
    planets[7].angle = 0;
}

void update_orbit(Planet *planet) {
    // Update the angle of the planet based on its orbital velocity
    planet->angle += (planet->orbital_velocity / planet->distance_from_sun) * TIME_STEP * M_PI / 180; // convert to radians
    if (planet->angle >= 2 * M_PI) {
        planet->angle -= 2 * M_PI; // Keep angle within 0 to 2π
    }
}

void display_solar_system(Planet planets[]) {
    printf("\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance_from_sun * cos(planets[i].angle);
        double y = planets[i].distance_from_sun * sin(planets[i].angle);
        printf("Planet: %-10s | Distance: %.2f million km | Position: (%.2f, %.2f)\n", 
               planets[i].name, 
               planets[i].distance_from_sun, 
               x, 
               y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    while (1) {
        system("clear"); // Clear console (Linux)
        display_solar_system(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_orbit(&planets[i]);
        }
        sleep(TIME_STEP); // Pause for the given time step
    }

    return 0;
}
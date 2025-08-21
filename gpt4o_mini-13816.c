//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 86400 // One day in seconds

typedef struct {
    char name[20];
    double mass; // in kg
    double distance; // from the sun in meters
    double velocity; // in m/s
    double position; // in meters
    double color[3]; // RGB color
} Planet;

void initialize_planets(Planet *planets) {
    // Initialize the planets with their mass, distance from the sun, and initial velocity
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.285e+23;
    planets[0].distance = 5.791e+10;
    planets[0].velocity = 47.872;
    planets[0].color[0] = 0.5; planets[0].color[1] = 0.5; planets[0].color[2] = 0.5;

    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.867e+24;
    planets[1].distance = 1.082e+11;
    planets[1].velocity = 35.020;
    planets[1].color[0] = 1.0; planets[1].color[1] = 0.9; planets[1].color[2] = 0.7;

    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e+24;
    planets[2].distance = 1.496e+11;
    planets[2].velocity = 29.783;
    planets[2].color[0] = 0.0; planets[2].color[1] = 0.0; planets[2].color[2] = 1.0;

    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.417e+23;
    planets[3].distance = 2.279e+11;
    planets[3].velocity = 24.077;
    planets[3].color[0] = 1.0; planets[3].color[1] = 0.2; planets[3].color[2] = 0.2;

    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e+27;
    planets[4].distance = 7.785e+11;
    planets[4].velocity = 13.074;
    planets[4].color[0] = 0.8; planets[4].color[1] = 0.5; planets[4].color[2] = 0.2;

    strcpy(planets[5].name, "Saturn");
    planets[5].mass = 5.683e+26;
    planets[5].distance = 1.433e+12;
    planets[5].velocity = 9.689;
    planets[5].color[0] = 1.0; planets[5].color[1] = 0.9; planets[5].color[2] = 0.6;

    strcpy(planets[6].name, "Uranus");
    planets[6].mass = 8.681e+25;
    planets[6].distance = 2.871e+12;
    planets[6].velocity = 6.804;
    planets[6].color[0] = 0.5; planets[6].color[1] = 0.6; planets[6].color[2] = 0.7;

    strcpy(planets[7].name, "Neptune");
    planets[7].mass = 1.024e+26;
    planets[7].distance = 4.495e+12;
    planets[7].velocity = 5.433;
    planets[7].color[0] = 0.0; planets[7].color[1] = 0.2; planets[7].color[2] = 0.6;
}

void update_positions(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        // Update the position of each planet based on its velocity
        planets[i].position += planets[i].velocity * TIME_STEP;
        // Keeping the position in relation to its orbital path
        if (planets[i].position > planets[i].distance) {
            planets[i].position -= planets[i].distance;
        }
    }
}

void display_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet: %s | Position: %.2f m | Velocity: %.2f m/s | Mass: %.2e kg\n",
               planets[i].name, planets[i].position, planets[i].velocity, planets[i].mass);
    }
}

int main() {
    const int num_planets = 8;
    Planet planets[num_planets];

    initialize_planets(planets);
    
    // Simulation loop for a whole year
    for (int day = 0; day < 365; day++) {
        printf("\nDay %d:\n", day + 1);
        update_positions(planets, num_planets);
        display_planets(planets, num_planets);
        usleep(500000); // Sleep for 0.5 seconds for better visualization
    }

    return 0;
}
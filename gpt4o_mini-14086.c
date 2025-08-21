//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define NUM_PLANETS 8
#define TIME_STEP 0.1    // Time step for simulation updates

typedef struct {
    char name[20];
    double distance;     // Distance from the sun in million km
    double radius;       // Radius in km
    double orbitSpeed;   // Orbital speed in km/s
    double angle;        // Current angle in radians
} Planet;

Planet planets[NUM_PLANETS];

void init_planets() {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91;    // Mercury's average distance from Sun
    planets[0].radius = 2439.7;
    planets[0].orbitSpeed = 47.87;
    planets[0].angle = 0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.21;
    planets[1].radius = 6051.8;
    planets[1].orbitSpeed = 35.02;
    planets[1].angle = 0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.6;
    planets[2].radius = 6371.0;
    planets[2].orbitSpeed = 29.78;
    planets[2].angle = 0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.94;
    planets[3].radius = 3389.5;
    planets[3].orbitSpeed = 24.077;
    planets[3].angle = 0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.57;
    planets[4].radius = 69911;
    planets[4].orbitSpeed = 13.07;
    planets[4].angle = 0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1427.0;
    planets[5].radius = 58232;
    planets[5].orbitSpeed = 9.69;
    planets[5].angle = 0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2871.0;
    planets[6].radius = 25362;
    planets[6].orbitSpeed = 6.81;
    planets[6].angle = 0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4497.1;
    planets[7].radius = 24622;
    planets[7].orbitSpeed = 5.43;
    planets[7].angle = 0;
}

void update_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].orbitSpeed * TIME_STEP) / planets[i].distance;
        if (planets[i].angle >= 2 * PI) {
            planets[i].angle -= 2 * PI;
        }
    }
}

void display_solar_system() {
    printf("\n--- Solar System Simulation ---\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("Planet: %-10s | Distance: %.2f million km | Position: (%.2f, %.2f)\n",
               planets[i].name, planets[i].distance, x, y);
    }
    printf("\n--------------------------------\n");
}

int main() {
    init_planets();
    while (1) {
        display_solar_system();
        update_planets();
        usleep(500000); // Sleep for half a second
    }
    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SOLAR_RADIUS 20 // Scale for solar system simulation

typedef struct {
    char name[20];
    float distance; // Distance from the sun
    float radius;   // Radius of the planet
    float angle;    // Current angle for rotation
    float speed;    // Speed of rotation
} Planet;

void initialize_planets(Planet *planets) {
    // Initializing planets with name, distance from sun, radius, rotation angle, and speed
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 1.0 * SOLAR_RADIUS;
    planets[0].radius = 0.4;
    planets[0].angle = 0.0;
    planets[0].speed = 0.24;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 1.5 * SOLAR_RADIUS;
    planets[1].radius = 0.9;
    planets[1].angle = 0.0;
    planets[1].speed = 0.615;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 2.0 * SOLAR_RADIUS;
    planets[2].radius = 0.9;
    planets[2].angle = 0.0;
    planets[2].speed = 1.0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 2.5 * SOLAR_RADIUS;
    planets[3].radius = 0.5;
    planets[3].angle = 0.0;
    planets[3].speed = 0.53;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 5.2 * SOLAR_RADIUS;
    planets[4].radius = 1.0;
    planets[4].angle = 0.0;
    planets[4].speed = 0.084;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 9.5 * SOLAR_RADIUS;
    planets[5].radius = 0.85;
    planets[5].angle = 0.0;
    planets[5].speed = 0.034;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 19.2 * SOLAR_RADIUS;
    planets[6].radius = 0.4;
    planets[6].angle = 0.0;
    planets[6].speed = 0.014;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 30.1 * SOLAR_RADIUS;
    planets[7].radius = 0.39;
    planets[7].angle = 0.0;
    planets[7].speed = 0.01;
}

void update_planets(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed; // Update angle based on speed
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Keep angle within bounds
        }
    }
}

void draw_solar_system(Planet *planets) {
    printf("\033[H\033[J"); // Clear the terminal

    // Draw the sun
    printf("   @   \n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        int x = (int)(planets[i].distance * cos(planets[i].angle));
        int y = (int)(planets[i].distance * sin(planets[i].angle));
        
        // Draw each planet offset from the sun
        printf("Planet: %-10s Position: (%2d, %2d)\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    while (1) {
        update_planets(planets);
        draw_solar_system(planets);
        usleep(100000); // Sleep for a short duration
    }
    
    return 0;
}
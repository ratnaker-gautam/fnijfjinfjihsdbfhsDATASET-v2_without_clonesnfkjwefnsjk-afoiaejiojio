//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8

typedef struct {
    char name[20];
    double distance; // in million km
    double size;     // in km
    double speed;    // in km/s
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with some artistic flair
    snprintf(planets[0].name, 20, "Mercury");
    planets[0].distance = 57.91;
    planets[0].size = 0.3825 * 12742; // Scale down to Earth's diameter
    planets[0].speed = 47.87;

    snprintf(planets[1].name, 20, "Venus");
    planets[1].distance = 108.2;
    planets[1].size = 0.9499 * 12742;
    planets[1].speed = 35.02;

    snprintf(planets[2].name, 20, "Earth");
    planets[2].distance = 149.6;
    planets[2].size = 12742;
    planets[2].speed = 29.78;

    snprintf(planets[3].name, 20, "Mars");
    planets[3].distance = 227.9;
    planets[3].size = 0.532 * 12742;
    planets[3].speed = 24.077;

    snprintf(planets[4].name, 20, "Jupiter");
    planets[4].distance = 778.5;
    planets[4].size = 139820; // Largest planet
    planets[4].speed = 13.07;

    snprintf(planets[5].name, 20, "Saturn");
    planets[5].distance = 1427;
    planets[5].size = 116460;
    planets[5].speed = 9.69;

    snprintf(planets[6].name, 20, "Uranus");
    planets[6].distance = 2871;
    planets[6].size = 50724;
    planets[6].speed = 6.81;

    snprintf(planets[7].name, 20, "Neptune");
    planets[7].distance = 4497.1;
    planets[7].size = 49244;
    planets[7].speed = 5.43;
}

void display_solar_system(Planet planets[], double time) {
    system("clear"); // Clear the screen for a fresh display

    printf("                      Solar System Simulation                    \n");
    printf("--------------------------------------------------------------\n");
    printf("                    ~~~ Planets in Motion ~~~                   \n");
    printf("Distance (M km) |   Size (km)   | Name                       \n");
    printf("--------------------------------------------------------------\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate position based on time and speed
        double pos_x = planets[i].distance * cos(planets[i].speed * time / 1000); // Scale time for aesthetics
        double pos_y = planets[i].distance * sin(planets[i].speed * time / 1000);

        printf("%-15.2f | %-15.2f | %-20s @ (%.2f, %.2f)\n",
               planets[i].distance, planets[i].size, planets[i].name, pos_x, pos_y);
    }

    printf("--------------------------------------------------------------\n");
    printf("Note: The positions are approximate based on a circular orbit model.\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    double time = 0; // Simulate over time
    while (1) {
        display_solar_system(planets, time);
        time += 0.1; // Increment time for the next frame
        usleep(100000); // Sleep for 0.1 seconds for a smoother animation effect
    }

    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 3
#define SCALE 10
#define SPACING 2

typedef struct {
    char *name;
    float distance_from_sun; // in arbitrary units
    float size; // in arbitrary units
    float orbit_time; // in seconds
} Planet;

void init_planets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 0.4 * SCALE, 0.1 * SCALE, 0.24};
    planets[1] = (Planet){"Venus", 0.7 * SCALE, 0.2 * SCALE, 0.615};
    planets[2] = (Planet){"Earth", 1.0 * SCALE, 0.2 * SCALE, 1.0};
    planets[3] = (Planet){"Mars", 1.5 * SCALE, 0.15 * SCALE, 1.88};
    planets[4] = (Planet){"Jupiter", 5.2 * SCALE, 0.5 * SCALE, 11.86};
    planets[5] = (Planet){"Saturn", 9.5 * SCALE, 0.4 * SCALE, 29.46};
    planets[6] = (Planet){"Uranus", 19.2 * SCALE, 0.3 * SCALE, 84.01};
    planets[7] = (Planet){"Neptune", 30.1 * SCALE, 0.3 * SCALE, 164.79};
}

void draw_solar_system(Planet planets[], float time) {
    system("clear"); // Clear the console for a cleaner display

    // Draw Sun
    printf("Sun\n");
    for (int i = 0; i < SUN_RADIUS; i++) {
        printf("  ");
    }
    printf("O\n");

    // Draw Planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        float angle = (time / planets[i].orbit_time) * 2 * M_PI;
        int posX = (int)(planets[i].distance_from_sun * cos(angle));
        int posY = (int)(planets[i].distance_from_sun * sin(angle));
        
        // Print leading spaces for alignment
        for (int j = 0; j < (posY + SUN_RADIUS); j++) {
            printf(" ");
        }
        printf("%s", planets[i].name);
        
        // Print additional spaces based on size
        for (int j = 0; j < (planets[i].size * SCALE); j++) {
            printf(" ");
        }
        printf("O\n");
    }

    // Delay for better visualization
    usleep(500000); // Sleep for 0.5 seconds
}

int main() {
    Planet planets[NUM_PLANETS];
    float time = 0.0;
    
    init_planets(planets);

    while (1) {
        draw_solar_system(planets, time);
        time += 0.01; // Increment time for the next frame
    }

    return 0;
}
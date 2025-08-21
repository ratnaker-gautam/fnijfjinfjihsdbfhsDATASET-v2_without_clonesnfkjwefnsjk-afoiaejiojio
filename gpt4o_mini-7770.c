//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define ORBIT_SCALE 10.0

typedef struct {
    const char *name;
    float distance;  // Distance from the sun in arbitrary units
    float angle;     // Current angle in the orbit
    float speed;     // Speed of orbit in degrees per step
} Planet;

void initialize_planets(Planet planets[]);
void update_planets(Planet planets[]);
void draw_solar_system(const Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];

    // Initialize planets
    initialize_planets(planets);

    // Simulation loop
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        draw_solar_system(planets);
        update_planets(planets);
        usleep(200000);  // Sleep for 0.2 seconds to slow down the simulation
    }

    return 0;
}

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 0.39 * ORBIT_SCALE, 0.0, 4.74};
    planets[1] = (Planet){"Venus", 0.72 * ORBIT_SCALE, 0.0, 3.50};
    planets[2] = (Planet){"Earth", 1.0 * ORBIT_SCALE, 0.0, 2.99};
    planets[3] = (Planet){"Mars", 1.52 * ORBIT_SCALE, 0.0, 2.41};
    planets[4] = (Planet){"Jupiter", 5.20 * ORBIT_SCALE, 0.0, 1.31};
    planets[5] = (Planet){"Saturn", 9.58 * ORBIT_SCALE, 0.0, 0.97};
    planets[6] = (Planet){"Uranus", 19.22 * ORBIT_SCALE, 0.0, 0.68};
    planets[7] = (Planet){"Neptune", 30.05 * ORBIT_SCALE, 0.0, 0.54};
}

void update_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;  // Wrap around
        }
    }
}

void draw_solar_system(const Planet planets[]) {
    printf("\033[H\033[J");  // Clear the console

    // Draw the sun
    printf("   *   \n");
    printf("  * *  \n");
    printf(" *   * \n");
    printf("   *   \n\n");

    // Draw planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * cos(planets[i].angle * M_PI / 180.0);
        float y = planets[i].distance * sin(planets[i].angle * M_PI / 180.0);

        // Positioning is simplified to print coordinates to the console
        printf("%s: (%4.2f, %4.2f)\n", planets[i].name, x, y);
    }

    // Print a separator for clarity
    printf("\n====================================\n\n");
}
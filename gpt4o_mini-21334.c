//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define TIME_STEP 0.1 // Arbitrary time increment for simulation
#define SCALE 50.0 // Scale for visualization

typedef struct {
    char name[20];
    float distance; // Distance from the sun
    float speed; // Orbital speed
    float angle; // Current angle in orbit
} Planet;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39;
    planets[0].speed = 4.74;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72;
    planets[1].speed = 3.50;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.00;
    planets[2].speed = 2.98;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52;
    planets[3].speed = 2.41;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.20;
    planets[4].speed = 1.31;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58;
    planets[5].speed = 0.97;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.22;
    planets[6].speed = 0.68;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.05;
    planets[7].speed = 0.54;
}

void print_solar_system(Planet planets[], int step) {
    printf("\n-------------------- SOLAR SYSTEM SIMULATION --------------------\n");
    printf("Step: %d\n", step);

    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * cos(planets[i].angle) * SCALE;
        float y = planets[i].distance * sin(planets[i].angle) * SCALE;

        printf("%s: (%.2f, %.2f)\n", planets[i].name, x, y);
    }
}

void update_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed * TIME_STEP / planets[i].distance;
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        print_solar_system(planets, step);
        update_planets(planets);
        usleep(500000); // Pause for half a second to simulate time passing
    }

    printf("\n---------------------------- END OF SIMULATION ----------------------------\n");
    return 0;
}
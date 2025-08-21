//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: scalable
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass;
    double distance;
    double orbital_speed;
    double rotation_speed;
    double x_position;
    double y_position;
    double z_position;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 59.2, 48.0, 0.0, 0.0, 0.0, 0.0},
    {"Venus", 0.815, 67.2, 35.0, 0.0, 0.0, 0.0, 0.0},
    {"Earth", 1.0, 93.0, 29.8, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.105, 248.0, 24.0, 0.0, 0.0, 0.0, 0.0},
    {"Jupiter", 5.9e-3, 5.20e11, 13.0, 0.0, 0.0, 0.0, 0.0},
    {"Saturn", 5.68e-3, 8.86e11, 9.6, 0.0, 0.0, 0.0, 0.0},
    {"Uranus", 4.83e-3, 2.80e12, 6.8, 0.0, 0.0, 0.0, 0.0},
    {"Neptune", 1.03e-3, 2.79e12, 5.4, 0.0, 0.0, 0.0, 0.0}
};

void update_positions(void) {
    double t = 0.0;
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x_position = planets[i].distance * sin(planets[i].orbital_speed * t);
        planets[i].y_position = planets[i].distance * cos(planets[i].orbital_speed * t);
        planets[i].z_position = 0.0;
        t += 0.01;
    }
}

void simulate_solar_system(void) {
    update_positions();

    // Display the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x_position, planets[i].y_position, planets[i].z_position);
    }
}

int main() {
    simulate_solar_system();

    return 0;
}
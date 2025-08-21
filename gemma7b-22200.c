//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: synchronous
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass;
    double distance;
    double orbital_speed;
    double tilt;
    double current_position_x;
    double current_position_y;
    double current_position_z;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 59.1, 29.7, 0.0, 0.25, -0.12, 0.0},
    {"Venus", 0.815, 67.2, 24.0, 12.0, 0.62, 0.0, 0.0},
    {"Earth", 1.0, 93.0, 16.7, 23.5, 0.0, 1.0, 0.0},
    {"Mars", 0.105, 248.0, 24.0, 24.0, -0.5, 0.8, 0.0},
    {"Jupiter", 5.9e-3, 5.20e11, 13.0, 0.0, 0.0, 0.0, 0.0},
    {"Saturn", 5.8e-3, 8.90e11, 9.0, 0.0, 0.0, 0.0, 0.0},
    {"Uranus", 1.0e-3, 2.80e11, 6.8, 97.0, 0.0, 0.0, 0.0},
    {"Neptune", 1.0e-3, 4.50e11, 6.8, 29.0, 0.0, 0.0, 0.0}
};

void calculate_planetary_positions(double time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].current_position_x = planets[i].distance * sin(planets[i].orbital_speed * time) * cos(planets[i].tilt);
        planets[i].current_position_y = planets[i].distance * sin(planets[i].orbital_speed * time) * sin(planets[i].tilt);
        planets[i].current_position_z = planets[i].distance * cos(planets[i].orbital_speed * time);
    }
}

int main() {
    int i;
    double time = 0.0;

    for (i = 0; i < 1000; i++) {
        calculate_planetary_positions(time);
        time += 0.01;
    }

    for (i = 0; i < NUM_PLANETS; i++) {
        printf("%s position: x = %.2f, y = %.2f, z = %.2f\n", planets[i].name, planets[i].current_position_x, planets[i].current_position_y, planets[i].current_position_z);
    }

    return 0;
}
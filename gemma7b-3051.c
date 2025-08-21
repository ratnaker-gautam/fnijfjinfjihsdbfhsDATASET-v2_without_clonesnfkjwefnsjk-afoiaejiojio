//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: irregular
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass, distance, orbital_speed, rotation_speed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 51.8, 48.0, 0.0, 1},
    {"Venus", 0.81, 67.2, 36.0, 0.0, 2},
    {"Earth", 1.0, 93.0, 29.7, 0.0, 3},
    {"Mars", 0.64, 248.0, 24.0, 0.0, 4},
    {"Jupiter", 5.9, 520.0, 13.0, 0.0, 5},
    {"Saturn", 5.8, 886.0, 9.0, 0.0, 6},
    {"Uranus", 1.0, 1921.0, 6.8, 0.0, 7},
    {"Neptune", 1.0, 2.792e+04, 5.4, 0.0, 8},
    {"Pluto", 0.002, 2.58e+04, 4.8, 0.0, 9}
};

void draw_planets(void) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("Draw a red circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 2:
                printf("Draw a yellow circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 3:
                printf("Draw a green circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 4:
                printf("Draw a brown circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 5:
                printf("Draw a red-orange circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 6:
                printf("Draw a blue circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 7:
                printf("Draw a purple circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 8:
                printf("Draw a gray circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 9:
                printf("Draw a maroon circle of mass %f at distance %f, orbital speed %f, and rotation speed %f.\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
        }
    }
}

int main() {
    draw_planets();

    return 0;
}
//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: calm
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass, distance, orbital_speed, rotation_speed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Sun", 330000, 0, 0, 0, 0},
    {"Mercury", 0.055, 59, 48, 0, 1},
    {"Venus", 0.81, 67, 24, 0, 2},
    {"Earth", 1.0, 93, 16, 0, 3},
    {"Mars", 0.105, 248, 24, 0, 4},
    {"Jupiter", 517, 520, 13, 0, 5},
    {"Saturn", 95, 886, 9, 0, 6},
    {"Uranus", 14.5, 1921, 6, 0, 7},
    {"Neptune", 17.2, 2.79e9, 4, 0, 8}
};

void draw_planets() {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("Draw a red circle of mass %f at distance %f, orbital speed %f, and rotation speed %f\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 2:
                printf("Draw a yellow circle of mass %f at distance %f, orbital speed %f, and rotation speed %f\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 3:
                printf("Draw a green circle of mass %f at distance %f, orbital speed %f, and rotation speed %f\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 4:
                printf("Draw a brown circle of mass %f at distance %f, orbital speed %f, and rotation speed %f\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 5:
                printf("Draw a red-orange circle of mass %f at distance %f, orbital speed %f, and rotation speed %f\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 6:
                printf("Draw a blue circle of mass %f at distance %f, orbital speed %f, and rotation speed %f\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 7:
                printf("Draw a purple circle of mass %f at distance %f, orbital speed %f, and rotation speed %f\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
            case 8:
                printf("Draw a grey circle of mass %f at distance %f, orbital speed %f, and rotation speed %f\n", planets[i].mass, planets[i].distance, planets[i].orbital_speed, planets[i].rotation_speed);
                break;
        }
    }
}

int main() {
    draw_planets();
    return 0;
}
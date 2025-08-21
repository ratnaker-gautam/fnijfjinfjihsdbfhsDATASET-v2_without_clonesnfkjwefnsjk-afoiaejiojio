//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: complex
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass, radius, distance, orbital_speed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 0.02, 51.0, 48.0, 1},
    {"Venus", 0.81, 0.06, 67.2, 36.0, 2},
    {"Earth", 1.0, 0.08, 93.0, 29.7, 3},
    {"Mars", 0.64, 0.09, 248.0, 24.0, 4},
    {"Jupiter", 5.9e-3, 0.09, 520.0, 13.0, 5},
    {"Saturn", 5.8e-3, 0.09, 886.0, 9.0, 6},
    {"Uranus", 1.0e-3, 0.08, 2.8e6, 6.8, 7},
    {"Neptune", 1.0e-3, 0.08, 4.5e6, 5.0, 8}
};

void draw_planets(void) {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("Drawing red planet %s...\n", planets[i].name);
                break;
            case 2:
                printf("Drawing yellow planet %s...\n", planets[i].name);
                break;
            case 3:
                printf("Drawing green planet %s...\n", planets[i].name);
                break;
            case 4:
                printf("Drawing blue planet %s...\n", planets[i].name);
                break;
            case 5:
                printf("Drawing brown planet %s...\n", planets[i].name);
                break;
            case 6:
                printf("Drawing orange planet %s...\n", planets[i].name);
                break;
            case 7:
                printf("Drawing purple planet %s...\n", planets[i].name);
                break;
            case 8:
                printf("Drawing gray planet %s...\n", planets[i].name);
                break;
        }
    }
}

int main(void) {
    draw_planets();
    return 0;
}
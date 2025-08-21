//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass;
    double distance;
    double orbital_speed;
    double rotation_speed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.05, 51, 29.7, 0.0, 1},
    {"Venus", 0.81, 67, 24.0, 0.0, 2},
    {"Earth", 1.0, 93, 16.0, 0.0, 3},
    {"Mars", 0.10, 248, 16.0, 0.0, 4},
    {"Jupiter", 5.9e-3, 520, 13.0, 0.0, 5},
    {"Saturn", 5.8e-3, 886, 9.0, 0.0, 6},
    {"Uranus", 1.0e-3, 1.78e6, 6.8, 0.0, 7},
    {"Neptune", 1.0e-3, 2.29e6, 6.0, 0.0, 8},
    {"Pluto", 0.002, 2.48e6, 4.8, 0.0, 9}
};

void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("Drawing a red %s...\n", planets[i].name);
                break;
            case 2:
                printf("Drawing a yellow %s...\n", planets[i].name);
                break;
            case 3:
                printf("Drawing a green %s...\n", planets[i].name);
                break;
            case 4:
                printf("Drawing a brown %s...\n", planets[i].name);
                break;
            case 5:
                printf("Drawing a grey %s...\n", planets[i].name);
                break;
            case 6:
                printf("Drawing a blue %s...\n", planets[i].name);
                break;
            case 7:
                printf("Drawing a purple %s...\n", planets[i].name);
                break;
            case 8:
                printf("Drawing a navy %s...\n", planets[i].name);
                break;
            case 9:
                printf("Drawing a pink %s...\n", planets[i].name);
                break;
        }
    }
}

int main() {
    draw_planets();

    return 0;
}
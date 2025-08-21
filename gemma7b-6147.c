//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass, distance, orbital_speed, rotation_speed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 59.2, 48.0, 0.0, 1},
    {"Venus", 0.815, 67.2, 35.0, 0.0, 2},
    {"Earth", 1.0, 93.0, 29.7, 0.0, 3},
    {"Mars", 0.643, 248.0, 24.0, 0.0, 4},
    {"Jupiter", 5.9e-3, 520.0, 13.0, 0.0, 5},
    {"Saturn", 5.8e-3, 886.0, 9.0, 0.0, 6},
    {"Uranus", 1.0e-3, 2.86e6, 6.8, 0.0, 7},
    {"Neptune", 1.0e-3, 4.52e6, 5.0, 0.0, 8}
};

void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("Drawing Mercury in red...\n");
                break;
            case 2:
                printf("Drawing Venus in yellow...\n");
                break;
            case 3:
                printf("Drawing Earth in green...\n");
                break;
            case 4:
                printf("Drawing Mars in orange...\n");
                break;
            case 5:
                printf("Drawing Jupiter in brown...\n");
                break;
            case 6:
                printf("Drawing Saturn in gray...\n");
                break;
            case 7:
                printf("Drawing Uranus in blue...\n");
                break;
            case 8:
                printf("Drawing Neptune in purple...\n");
                break;
        }
    }
}

int main() {
    draw_planets();
    return 0;
}
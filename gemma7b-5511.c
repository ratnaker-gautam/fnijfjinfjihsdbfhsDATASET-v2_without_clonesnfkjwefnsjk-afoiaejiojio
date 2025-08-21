//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass, distance, orbital_speed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 59.1, 29.7, 1},
    {"Venus", 0.815, 67.2, 24.0, 2},
    {"Earth", 1.0, 93.0, 16.7, 3},
    {"Mars", 0.105, 248.0, 24.0, 4},
    {"Jupiter", 5.9, 520.0, 13.8, 5},
    {"Saturn", 0.95, 886.0, 9.6, 6},
    {"Uranus", 0.05, 2.870E+04, 6.8, 7},
    {"Neptune", 0.01, 2.790E+04, 6.8, 8}
};

void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("Drawing Mercury in red...\n");
                break;
            case 2:
                printf("Drawing Venus in orange...\n");
                break;
            case 3:
                printf("Drawing Earth in green...\n");
                break;
            case 4:
                printf("Drawing Mars in brown...\n");
                break;
            case 5:
                printf("Drawing Jupiter in brown...\n");
                break;
            case 6:
                printf("Drawing Saturn in yellow...\n");
                break;
            case 7:
                printf("Drawing Uranus in blue...\n");
                break;
            case 8:
                printf("Drawing Neptune in blue...\n");
                break;
        }
    }
}

int main() {
    draw_planets();
    return 0;
}
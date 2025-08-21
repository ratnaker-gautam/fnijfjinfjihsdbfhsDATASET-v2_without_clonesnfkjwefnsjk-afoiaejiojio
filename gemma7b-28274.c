//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass, distance, orbitalSpeed, rotationSpeed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Sun", 998000, 0, 0, 0, 1},
    {"Mercury", 0.055, 59, 29.6, 0, 2},
    {"Venus", 0.815, 62, 23.0, 0, 3},
    {"Earth", 1.0, 67.2, 16.0, 0, 4},
    {"Mars", 0.105, 248, 24.0, 0, 5},
    {"Jupiter", 517000, 520, 13.0, 0, 6},
    {"Saturn", 95000, 886, 9.0, 0, 7},
    {"Uranus", 14.5, 1920, 6.8, 0, 8}
};

void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("Drawing the Sun in red...\n");
                break;
            case 2:
                printf("Drawing Mercury in gray...\n");
                break;
            case 3:
                printf("Drawing Venus in orange...\n");
                break;
            case 4:
                printf("Drawing Earth in green...\n");
                break;
            case 5:
                printf("Drawing Mars in brown...\n");
                break;
            case 6:
                printf("Drawing Jupiter in yellow...\n");
                break;
            case 7:
                printf("Drawing Saturn in gray...\n");
                break;
            case 8:
                printf("Drawing Uranus in blue...\n");
                break;
        }
    }
}

int main() {
    draw_planets();

    return 0;
}
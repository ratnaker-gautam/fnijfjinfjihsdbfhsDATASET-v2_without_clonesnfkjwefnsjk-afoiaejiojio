//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass, distance, orbitalSpeed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Sun", 998000, 0, 0, 0},
    {"Mercury", 0.055, 59, 30, 1},
    {"Venus", 0.815, 67, 24, 2},
    {"Earth", 1.0, 93, 16, 3},
    {"Mars", 0.105, 248, 14, 4},
    {"Jupiter", 530, 520, 13, 5},
    {"Saturn", 95, 886, 9, 6},
    {"Uranus", 14.5, 1920, 6, 7}
};

void drawPlanets() {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 0:
                printf("Drawing sun in yellow...\n");
                break;
            case 1:
                printf("Drawing Mercury in gray...\n");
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
                printf("Drawing Jupiter in red...\n");
                break;
            case 6:
                printf("Drawing Saturn in gray...\n");
                break;
            case 7:
                printf("Drawing Uranus in blue...\n");
                break;
        }
    }
}

int main() {
    drawPlanets();
    return 0;
}
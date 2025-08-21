//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass, distance, orbitalSpeed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 51.0, 48.0, 1},
    {"Venus", 0.815, 67.2, 35.0, 2},
    {"Earth", 1.0, 93.0, 29.7, 3},
    {"Mars", 0.643, 248.0, 24.0, 4},
    {"Jupiter", 5.972, 520.0, 13.0, 5},
    {"Saturn", 5.882, 886.0, 9.0, 6},
    {"Uranus", 1.058, 1920.0, 6.8, 7},
    {"Neptune", 1.033, 2.790E+04, 5.1, 8},
    {"Pluto", 0.002, 3.95E+04, 2.2, 9}
};

void draw_planets() {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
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
                printf("Drawing Saturn in grey...\n");
                break;
            case 7:
                printf("Drawing Uranus in blue...\n");
                break;
            case 8:
                printf("Drawing Neptune in violet...\n");
                break;
            case 9:
                printf("Drawing Pluto in black...\n");
                break;
        }
    }
}

int main() {
    draw_planets();
    return 0;
}
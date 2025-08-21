//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: standalone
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
    {"Sun", 330000, 0, 0, 0, 1},
    {"Mercury", 0.05, 58, 48, 0, 2},
    {"Venus", 0.8, 62, 35, 0, 3},
    {"Earth", 1.0, 93, 29, 0, 4},
    {"Mars", 0.1, 248, 24, 0, 5},
    {"Jupiter", 510, 520, 13, 0, 6},
    {"Saturn", 530, 886, 9, 0, 7},
    {"Uranus", 0.05, 2922, 6, 0, 8}
};

void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("Draw the Sun in red.\n");
                break;
            case 2:
                printf("Draw Mercury in gold.\n");
                break;
            case 3:
                printf("Draw Venus in orange.\n");
                break;
            case 4:
                printf("Draw Earth in blue.\n");
                break;
            case 5:
                printf("Draw Mars in red.\n");
                break;
            case 6:
                printf("Draw Jupiter in brown.\n");
                break;
            case 7:
                printf("Draw Saturn in gray.\n");
                break;
            case 8:
                printf("Draw Uranus in cyan.\n");
                break;
        }
    }
}

int main() {
    draw_planets();
    return 0;
}
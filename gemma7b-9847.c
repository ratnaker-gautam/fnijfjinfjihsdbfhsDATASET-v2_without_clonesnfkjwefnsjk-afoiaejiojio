//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass, radius, orbital_distance, orbital_speed;
    int color_index;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Sun", 998000, 696340, 0, 0, 0},
    {"Mercury", 0.055, 2439000, 59.2, 32.2, 1},
    {"Venus", 0.815, 6202000, 67.2, 24.6, 2},
    {"Earth", 1.0, 15190000, 93.0, 16.7, 3},
    {"Mars", 0.105, 24800000, 248.0, 24.6, 4},
    {"Jupiter", 530, 52000000, 520.0, 13.6, 5},
    {"Saturn", 95, 88600000, 886.0, 9.6, 6},
    {"Uranus", 14, 25800000, 258.0, 6.8, 7},
    {"Neptune", 17, 29200000, 292.0, 6.8, 8}
};

void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color_index) {
            case 0:
                printf("Drawing planet %s in red...\n", planets[i].name);
                break;
            case 1:
                printf("Drawing planet %s in green...\n", planets[i].name);
                break;
            case 2:
                printf("Drawing planet %s in blue...\n", planets[i].name);
                break;
            case 3:
                printf("Drawing planet %s in yellow...\n", planets[i].name);
                break;
            case 4:
                printf("Drawing planet %s in orange...\n", planets[i].name);
                break;
            case 5:
                printf("Drawing planet %s in purple...\n", planets[i].name);
                break;
            case 6:
                printf("Drawing planet %s in pink...\n", planets[i].name);
                break;
            case 7:
                printf("Drawing planet %s in gray...\n", planets[i].name);
                break;
            case 8:
                printf("Drawing planet %s in cyan...\n", planets[i].name);
                break;
        }
    }
}

int main() {
    draw_planets();
    return 0;
}
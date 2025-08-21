//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass, distance, speed, orbitalPeriod;
    int colour;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.05, 51.0, 0.24, 87, 1},
    {"Venus", 0.81, 67.2, 0.02, 225, 2},
    {"Earth", 1.0, 93.0, 0.01, 365, 3},
    {"Mars", 0.64, 248.0, 0.04, 687, 4},
    {"Jupiter", 5.9, 520.0, 0.09, 483, 5},
    {"Saturn", 0.95, 886.0, 0.06, 900, 6},
    {"Uranus", 1.0, 1780.0, 0.02, 840, 7},
    {"Neptune", 1.0, 2.280e+04, 0.01, 1610, 8},
    {"Pluto", 0.002, 3.960e+04, 0.002, 2480, 9}
};

void drawPlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].colour) {
            case 1:
                printf("  - %s (red)\n", planets[i].name);
                break;
            case 2:
                printf("  - %s (yellow)\n", planets[i].name);
                break;
            case 3:
                printf("  - %s (green)\n", planets[i].name);
                break;
            case 4:
                printf("  - %s (brown)\n", planets[i].name);
                break;
            case 5:
                printf("  - %s (orange)\n", planets[i].name);
                break;
            case 6:
                printf("  - %s (grey)\n", planets[i].name);
                break;
            case 7:
                printf("  - %s (blue)\n", planets[i].name);
                break;
            case 8:
                printf("  - %s (indigo)\n", planets[i].name);
                break;
            case 9:
                printf("  - %s (violet)\n", planets[i].name);
                break;
        }
    }
}

int main() {
    drawPlanets();
    return 0;
}
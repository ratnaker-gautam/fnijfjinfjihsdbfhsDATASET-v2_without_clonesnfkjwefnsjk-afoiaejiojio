//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: creative
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass, radius, orbital_distance, orbital_speed;
    int color;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 0.02, 59, 48, 1},
    {"Venus", 0.81, 0.06, 67, 32, 2},
    {"Earth", 1.0, 0.09, 93, 16, 3},
    {"Mars", 0.105, 0.11, 248, 24, 4},
    {"Jupiter", 5.9e-3, 0.29, 520, 14, 5},
    {"Saturn", 0.6e-3, 0.48, 880, 9, 6},
    {"Uranus", 0.1e-3, 0.53, 1.78e6, 11, 7},
    {"Neptune", 0.1e-3, 0.61, 2.26e6, 13, 8},
    {"Pluto", 0.002, 0.002, 3.96e9, 20, 9}
};

void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].color) {
            case 1:
                printf("  \033[31m%s\033[0m", planets[i].name);
                break;
            case 2:
                printf("  \033[32m%s\033[0m", planets[i].name);
                break;
            case 3:
                printf("  \033[33m%s\033[0m", planets[i].name);
                break;
            case 4:
                printf("  \033[34m%s\033[0m", planets[i].name);
                break;
            case 5:
                printf("  \033[35m%s\033[0m", planets[i].name);
                break;
            case 6:
                printf("  \033[36m%s\033[0m", planets[i].name);
                break;
            case 7:
                printf("  \033[37m%s\033[0m", planets[i].name);
                break;
            case 8:
                printf("  \033[38m%s\033[0m", planets[i].name);
                break;
            case 9:
                printf("  \033[39m%s\033[0m", planets[i].name);
                break;
        }

        printf("\n");
    }
}

int main() {
    draw_planets();

    return 0;
}
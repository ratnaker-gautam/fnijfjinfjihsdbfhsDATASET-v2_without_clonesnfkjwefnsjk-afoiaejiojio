//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Sun", 998000, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mercury", 0.05, -2.2e11, 0.0, 0.24, 0.0, 0.0},
    {"Venus", 0.81, -2.2e11, 0.0, 0.0, 0.0, 0.0},
    {"Earth", 1.0, -2.2e11, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.10, -2.2e11, 0.0, -0.06, 0.0, 0.0},
    {"Jupiter", 530, -5.2e11, 0.0, 0.0, 0.0, 0.0},
    {"Saturn", 95, -5.2e11, 0.0, 0.0, 0.0, 0.0},
    {"Uranus", 14, -5.2e11, 0.0, 0.0, 0.0, 0.0},
    {"Neptune", 17, -5.2e11, 0.0, 0.0, 0.0, 0.0}
};

void update_positions(void) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * 0.01;
        planets[i].y += planets[i].vy * 0.01;
        planets[i].z += planets[i].vz * 0.01;
    }
}

void update_velocities(void) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].vx *= 0.99;
        planets[i].vy *= 0.99;
        planets[i].vz *= 0.99;
    }
}

int main() {
    int year = 0;

    while (1) {
        update_positions();
        update_velocities();

        year++;

        if (year % 10 == 0) {
            printf("Year: %d\n", year);
            for (int i = 0; i < NUM_PLANETS; i++) {
                printf("%s: (%.2f, %.2f, %.2f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
            }
            printf("\n");
        }

        sleep(1);
    }

    return 0;
}
//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

typedef struct CelestialBody {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

CelestialBody planets[10] = {
    {"Sun", 998000, 0, 0, 0, 0, 0, 0},
    {"Mercury", 0.055, 5.8e10, 0, 0, 0, 0, 0},
    {"Venus", 0.815, 6.7e10, 0, 0, 0, 0, 0},
    {"Earth", 1, 9.2e10, 0, 0, 0, 0, 0},
    {"Mars", 0.105, 2.2e11, 0, 0, 0, 0, 0},
    {"Jupiter", 518, 5.2e11, 0, 0, 0, 0, 0},
    {"Saturn", 95, 9.5e11, 0, 0, 0, 0, 0},
    {"Uranus", 14, 1.7e12, 0, 0, 0, 0, 0},
    {"Neptune", 17, 2.2e12, 0, 0, 0, 0, 0}
};

void simulateSolarSystem() {
    for (int i = 0; i < 10; i++) {
        double ax = planets[i].vx * planets[i].mass;
        double ay = planets[i].vy * planets[i].mass;
        double az = planets[i].vz * planets[i].mass;

        planets[i].x += ax * 0.01;
        planets[i].y += ay * 0.01;
        planets[i].z += az * 0.01;
    }

    printf("Time: 1 year\n");
    for (int i = 0; i < 10; i++) {
        printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    simulateSolarSystem();

    return 0;
}
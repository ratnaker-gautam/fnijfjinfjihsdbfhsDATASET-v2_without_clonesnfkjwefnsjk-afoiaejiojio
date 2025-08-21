//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11

typedef struct Planet {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

void calculate_acceleration(Planet *p) {
    double ax = 0, ay = 0, az = 0;
    for (Planet *i = p; i != NULL; i++) {
        if (i != p) {
            double dx = p->x - i->x;
            double dy = p->y - i->y;
            double dz = p->z - i->z;
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * p->mass * i->mass / distance * distance;
            ax += force * dx / p->mass;
            ay += force * dy / p->mass;
            az += force * dz / p->mass;
        }
    }
    p->vx += ax * 0.1;
    p->vy += ay * 0.1;
    p->vz += az * 0.1;
}

int main() {
    Planet earth = {"Earth", 5.972e24, 0, 0, 0, 0, 0, 0};
    Planet mars = {"Mars", 0.643e24, 0, 0, 0, 0, 0, 0};

    while (1) {
        calculate_acceleration(&earth);
        calculate_acceleration(&mars);

        earth.x += earth.vx * 0.1;
        earth.y += earth.vy * 0.1;
        earth.z += earth.vz * 0.1;

        mars.x += mars.vx * 0.1;
        mars.y += mars.vy * 0.1;
        mars.z += mars.vz * 0.1;

        printf("Earth's position: (%.2f, %.2f, %.2f)\n", earth.x, earth.y, earth.z);
        printf("Mars's position: (%.2f, %.2f, %.2f)\n", mars.x, mars.y, mars.z);

        sleep(1);
    }
}
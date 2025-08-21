//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.674e-11

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double m;
} planet;

void update_acceleration(planet *p) {
    double r = sqrt(pow(p->x, 2) + pow(p->y, 2) + pow(p->z, 2));
    double r_sun = sqrt(pow(0, 2) + pow(0, 2) + pow(0, 2));
    double F = G * p->m * (1 / r_sun) * (1 / r);
    p->ax = F * p->x / r;
    p->ay = F * p->y / r;
    p->az = F * p->z / r;
}

void update_velocity(planet *p) {
    p->vx += p->ax;
    p->vy += p->ay;
    p->vz += p->az;
}

void update_position(planet *p) {
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
}

void print_planet(planet p) {
    printf("Planet (%lf, %lf, %lf) - Mass: %lf\n", p.x, p.y, p.z, p.m);
}

int main() {
    int num_planets;
    scanf("%d", &num_planets);

    planet *solar_system = malloc(num_planets * sizeof(planet));

    for (int i = 0; i < num_planets; i++) {
        printf("Enter planet data:\n");
        scanf("%lf %lf %lf %lf", &solar_system[i].x, &solar_system[i].y, &solar_system[i].z, &solar_system[i].m);
        solar_system[i].vx = 0;
        solar_system[i].vy = 0;
        solar_system[i].vz = 0;
        solar_system[i].ax = 0;
        solar_system[i].ay = 0;
        solar_system[i].az = 0;
    }

    while (1) {
        for (int i = 0; i < num_planets; i++) {
            update_acceleration(&solar_system[i]);
            update_velocity(&solar_system[i]);
            update_position(&solar_system[i]);
        }
    }

    return 0;
}
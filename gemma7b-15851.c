//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

#define G 6.674e-11

typedef struct Point {
    double x;
    double y;
    double z;
} Point;

typedef struct Planet {
    Point position;
    double mass;
    double radius;
    double gravity;
} Planet;

void calculate_gravity(Planet *planet1, Planet *planet2) {
    double dx = planet2->position.x - planet1->position.x;
    double dy = planet2->position.y - planet1->position.y;
    double dz = planet2->position.z - planet1->position.z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    planet1->gravity = G * planet2->mass * planet1->mass / distance;
}

int main() {
    Planet planet1;
    planet1.position.x = 0;
    planet1.position.y = 0;
    planet1.position.z = 0;
    planet1.mass = 1000;
    planet1.radius = 1;

    Planet planet2;
    planet2.position.x = 10;
    planet2.position.y = 0;
    planet2.position.z = 0;
    planet2.mass = 2000;
    planet2.radius = 1;

    calculate_gravity(&planet1, &planet2);

    printf("The gravity between planet1 and planet2 is: %.2lf", planet1.gravity);

    return 0;
}
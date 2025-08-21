//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Planet {
    char name[30];
    double mass;
    double position_x;
    double position_y;
} Planet;

void printPlanet(Planet p) {
    printf("\n---Planet %s---\n", p.name);
    printf("Mass: %.2f\n", p.mass);
    printf("Position: (%lf, %lf)\n", p.position_x, p.position_y);
}

Planet createPlanet(char* name, double mass, double x, double y) {
    Planet p;
    strcpy(p.name, name);
    p.mass = mass;
    p.position_x = x;
    p.position_y = y;
    return p;
}

double distance(Planet p1, Planet p2) {
    double dx = p1.position_x - p2.position_x;
    double dy = p1.position_y - p2.position_y;
    return sqrt(dx * dx + dy * dy);
}

double gravityForce(double G, double m1, double m2, double r) {
    double k = 6.67430e-11;
    return k * m1 * m2 / (r * r);
}

void updatePosition(Planet* p, double dt, Planet other) {
    double force = gravityForce(6.67430e-11, p->mass, other.mass, distance(*p, other));
    double accel_x = force / p->mass;
    double accel_y = force / p->mass;

    p->position_x += accel_x * dt;
    p->position_y += accel_y * dt;
    printf("\n%s: I have been flirting with %s and now we're dancing the gravity waltz!\n", p->name, other.name);
}

int main() {
    Planet earth = createPlanet("Earth", 5.97e24, 0, 0);
    Planet moon = createPlanet("Moon", 7.34e22, 385000, 4000000);

    printf("\n---Simulation Begins---\n");
    printPlanet(earth);
    printPlanet(moon);

    double dt = 86400; //1 day

    int steps = 30;

    for (int i = 0; i < steps; i++) {
        if (distance(earth, moon) < 385000) { // Collision detection
            printf("\nOops! %s and %s crashed into each other! The end!\n", earth.name, moon.name);
            break;
        }
        updatePosition(&earth, dt, moon);
        updatePosition(&moon, dt, earth);
        printPlanet(earth);
        printPlanet(moon);
    }

    printf("\n---Simulation Ends---\n");

    return 0;
}
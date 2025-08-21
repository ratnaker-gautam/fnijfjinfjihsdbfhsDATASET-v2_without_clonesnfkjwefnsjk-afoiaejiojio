//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PLANETS 10
#define G 6.67430e-11  // Gravitational constant

typedef struct {
    char name[30];
    double mass;      // in kg
    double x;         // x position
    double y;         // y position
    double vx;        // x velocity
    double vy;        // y velocity
} Planet;

void print_planet(Planet p) {
    printf("Planet: %s\n", p.name);
    printf("Mass: %e kg\n", p.mass);
    printf("Position: (%.2f, %.2f)\n", p.x, p.y);
    printf("Velocity: (%.2f, %.2f)\n", p.vx, p.vy);
}

double distance(Planet *p1, Planet *p2) {
    return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

void update_velocity(Planet *p, Planet *others, int num_planets, double dt) {
    double ax = 0, ay = 0;
    for (int i = 0; i < num_planets; i++) {
        if (&others[i] != p) {
            double r = distance(p, &others[i]);
            double force = G * p->mass * others[i].mass / (r * r);
            ax += force * (others[i].x - p->x) / p->mass / r;
            ay += force * (others[i].y - p->y) / p->mass / r;
        }
    }
    p->vx += ax * dt;
    p->vy += ay * dt;
}

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void simulate(Planet *planets, int num_planets, double dt, int steps) {
    for (int step = 0; step < steps; step++) {
        for (int i = 0; i < num_planets; i++) {
            update_velocity(&planets[i], planets, num_planets, dt);
        }
        for (int i = 0; i < num_planets; i++) {
            update_position(&planets[i], dt);
            print_planet(planets[i]);
        }
        printf("--------\n");
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    int num_planets = 0;

    // Define planets
    snprintf(planets[num_planets].name, sizeof(planets[num_planets].name), "Earth");
    planets[num_planets].mass = 5.972e24;  // kg
    planets[num_planets].x = 0;
    planets[num_planets].y = 0;
    planets[num_planets].vx = 0;
    planets[num_planets].vy = 0;
    num_planets++;

    snprintf(planets[num_planets].name, sizeof(planets[num_planets].name), "Mars");
    planets[num_planets].mass = 0.64171e24;  // kg
    planets[num_planets].x = 227.9e9;  // meters
    planets[num_planets].y = 0;
    planets[num_planets].vx = 0;
    planets[num_planets].vy = 24142;  // m/s
    num_planets++;

    // Simulation parameters
    double dt = 60;  // seconds
    int steps = 100; // number of simulation steps

    // Run simulation
    simulate(planets, num_planets, dt, steps);

    return 0;
}
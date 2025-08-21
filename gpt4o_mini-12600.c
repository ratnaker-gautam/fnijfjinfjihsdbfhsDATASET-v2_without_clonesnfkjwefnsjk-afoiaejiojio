//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Universal Gravitational Constant
#define PI 3.14159265358979323846
#define NUM_PLANETS 5

typedef struct {
    char name[20];
    double mass; // in kg
    double radius; // in meters
    double x, y; // position in meters
    double vx, vy; // velocity in m/s
} Planet;

void initialize_planet(Planet *p, const char* name, double mass, double radius, double x, double y, double vx, double vy) {
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->mass = mass;
    p->radius = radius;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

double calc_gravitational_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return 0; // Avoid division by zero
    return (G * p1->mass * p2->mass) / (distance * distance);
}

void update_velocity(Planet *p, double fx, double fy, double dt) {
    p->vx += fx / p->mass * dt;
    p->vy += fy / p->mass * dt;
}

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void print_planet_state(Planet *p) {
    printf("Planet: %s | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
            p->name, p->x, p->y, p->vx, p->vy);
}

void simulate(double dt, int steps) {
    Planet planets[NUM_PLANETS];
    initialize_planet(&planets[0], "Earth", 5.972e24, 6371e3, 0, 0, 0, 0);
    initialize_planet(&planets[1], "Mars", 6.417e23, 3389.5e3, 2.279e11, 0, 0, 24000);
    initialize_planet(&planets[2], "Venus", 4.867e24, 6051.8e3, 1.082e11, 0, 0, 35000);
    initialize_planet(&planets[3], "Jupiter", 1.898e27, 69911e3, 4.2e11, 0, 0, 13000);
    initialize_planet(&planets[4], "Saturn", 5.683e26, 58232e3, 1.429e12, 0, 0, 9500);

    for (int step = 0; step < steps; step++) {
        double forces[NUM_PLANETS][2] = {0};

        // Calculate forces
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double force = calc_gravitational_force(&planets[i], &planets[j]);
                    double dx = planets[j].x - planets[i].x;
                    double dy = planets[j].y - planets[i].y;
                    double distance = sqrt(dx * dx + dy * dy);
                    if (distance != 0) {
                        forces[i][0] += (force * dx / distance);  // Fx
                        forces[i][1] += (force * dy / distance);  // Fy
                    }
                }
            }
        }

        // Update velocities and positions
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_velocity(&planets[i], forces[i][0], forces[i][1], dt);
            update_position(&planets[i], dt);
        }

        // Output state of planets
        printf("Step %d:\n", step + 1);
        for (int i = 0; i < NUM_PLANETS; i++) {
            print_planet_state(&planets[i]);
        }
        printf("------------------------------------\n");
    }
}

int main() {
    srand(time(NULL));
    double dt = 60; // 1 minute
    int steps = 10; // number of simulation steps
    simulate(dt, steps);
    return 0;
}
//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define DT 1.0 // Time step (seconds)

// Structure to represent a planet
typedef struct {
    double mass; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Planet;

// Function to calculate the distance between two planets
double distance(Planet *p1, Planet *p2) {
    double dx = p1->x - p2->x;
    double dy = p1->y - p2->y;
    return sqrt(dx * dx + dy * dy);
}

// Function to calculate the gravitational force between two planets
void gravity(Planet *p1, Planet *p2) {
    double r = distance(p1, p2);
    double f = G * p1->mass * p2->mass / (r * r);
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double fx = f * dx / r;
    double fy = f * dy / r;
    p1->vx += fx / p1->mass * DT;
    p1->vy += fy / p1->mass * DT;
    p2->vx -= fx / p2->mass * DT;
    p2->vy -= fy / p2->mass * DT;
}

// Function to update the position and velocity of a planet
void update(Planet *p) {
    p->x += p->vx * DT;
    p->y += p->vy * DT;
}

// Function to print the position of a planet
void print(Planet *p) {
    printf("(%f, %f)\n", p->x, p->y);
}

// Main function
int main() {
    // Create two planets
    Planet p1 = {1.0e24, 0.0, 0.0, 0.0, 0.0};
    Planet p2 = {1.0e24, 1.0e11, 0.0, 0.0, 1000.0};

    // Simulate the motion of the planets for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        gravity(&p1, &p2);
        update(&p1);
        update(&p2);
        print(&p1);
        print(&p2);
    }

    return 0;
}
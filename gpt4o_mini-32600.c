//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11  // Gravitational constant
#define PI 3.14159265358979323846
#define NUM_CELESTIAL_BODIES 5

typedef struct {
    double mass;   // Mass in kg
    double x;      // X position in meters
    double y;      // Y position in meters
    double vx;     // X velocity in meters/second
    double vy;     // Y velocity in meters/second
} CelestialBody;

void initializeCelestialBodies(CelestialBody bodies[]);
void updatePositions(CelestialBody bodies[], double dt);
void calculateForces(CelestialBody bodies[]);
double calculateDistance(CelestialBody a, CelestialBody b);
void printPositions(const CelestialBody bodies[]);

int main() {
    CelestialBody bodies[NUM_CELESTIAL_BODIES];
    double dt = 1.0; // Time step in seconds
    int numSteps = 1000;

    initializeCelestialBodies(bodies);

    for (int step = 0; step < numSteps; step++) {
        calculateForces(bodies);
        updatePositions(bodies, dt);
        printPositions(bodies);
        if (step % 100 == 0) {
            printf("Step %d done.\n", step);
        }
    }

    return 0;
}

void initializeCelestialBodies(CelestialBody bodies[]) {
    srand(time(NULL));
    double masses[NUM_CELESTIAL_BODIES] = {1.989e30, 5.972e24, 7.348e22, 6.42e23, 3.3e23}; // Sun, Earth, Moon, Mars, Mercury
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        bodies[i].mass = masses[i];
        bodies[i].x = (rand() % 20000 - 10000) * 1e3;  // Random X position between -10,000,000 and 10,000,000
        bodies[i].y = (rand() % 20000 - 10000) * 1e3;  // Random Y position between -10,000,000 and 10,000,000
        bodies[i].vx = (rand() % 200 - 100) * 1e3;      // Random X velocity between -100,000 and 100,000
        bodies[i].vy = (rand() % 200 - 100) * 1e3;      // Random Y velocity between -100,000 and 100,000
    }
}

void updatePositions(CelestialBody bodies[], double dt) {
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

void calculateForces(CelestialBody bodies[]) {
    double fx[NUM_CELESTIAL_BODIES] = {0};
    double fy[NUM_CELESTIAL_BODIES] = {0};

    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        for (int j = 0; j < NUM_CELESTIAL_BODIES; j++) {
            if (i != j) {
                double dist = calculateDistance(bodies[i], bodies[j]);
                double force = G * bodies[i].mass * bodies[j].mass / (dist * dist);
                double angle = atan2(bodies[j].y - bodies[i].y, bodies[j].x - bodies[i].x);
                
                fx[i] += force * cos(angle);
                fy[i] += force * sin(angle);
            }
        }
    }

    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        bodies[i].vx += (fx[i] / bodies[i].mass);
        bodies[i].vy += (fy[i] / bodies[i].mass);
    }
}

double calculateDistance(CelestialBody a, CelestialBody b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void printPositions(const CelestialBody bodies[]) {
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        printf("Body %d -> Position: (%.2e, %.2e) | Velocity: (%.2e, %.2e)\n", 
                i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}
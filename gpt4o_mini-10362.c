//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: recursive
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11  // Gravitational constant
#define NUM_PLANETS 3

// Struct for a planet
typedef struct {
    char name[20];
    double mass;     // in kg
    double x, y;     // position in meters
    double vx, vy;   // velocity in m/s
} Planet;

// Function declarations
void calculateGravitationalForces(Planet planets[], int index);
void updatePlanetPositions(Planet planets[], double dt);
void printPlanetStates(const Planet planets[]);
double distance(Planet a, Planet b);
void simulate(Planet planets[], int steps, double dt, int iteration);

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, 0, 0, 0, 0},      // Mass and initial position and velocity
        {"Moon", 7.347673e22, 384400000, 0, 0, 1.022}, // (0, 0) for Earth and (384400000, 0) for Moon
        {"Mars", 6.4171e23, 227939100000, 0, 0, 0.24}  // Mars in meters from the Sun
    };

    int iterations = 10; // Number of iterations to simulate
    double deltaTime = 3600; // Time step in seconds (1 hour)

    simulate(planets, iterations, deltaTime, 0);

    return 0;
}

// Recursive simulation function
void simulate(Planet planets[], int steps, double dt, int iteration) {
    if (iteration >= steps) {
        return; // Base case: stop after defined number of iterations
    }

    calculateGravitationalForces(planets, 0);
    updatePlanetPositions(planets, dt);
    printPlanetStates(planets);

    // Recursive call for next iteration
    simulate(planets, steps, dt, iteration + 1);
}

// Calculate gravitational forces on each planet
void calculateGravitationalForces(Planet planets[], int index) {
    if (index >= NUM_PLANETS) {
        return; // Base case: process all planets
    }

    Planet *current = &planets[index];
    double fx = 0.0, fy = 0.0;

    for (int i = 0; i < NUM_PLANETS; i++) {
        if (i != index) {
            double d = distance(planets[index], planets[i]);
            double force = (G * current->mass * planets[i].mass) / (d * d);
            double angle = atan2(planets[i].y - current->y, planets[i].x - current->x);
            
            fx += force * cos(angle);
            fy += force * sin(angle);
        }
    }

    // Update velocities based on the forces
    current->vx += fx / current->mass;
    current->vy += fy / current->mass;

    // Recur to the next planet
    calculateGravitationalForces(planets, index + 1);
}

// Update positions of the planets
void updatePlanetPositions(Planet planets[], double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Print the state of each planet
void printPlanetStates(const Planet planets[]) {
    printf("\nPlanet States:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Name: %s, Position: (%.2f, %.2f) m, Velocity: (%.2f, %.2f) m/s\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

// Calculate distance between two planets
double distance(Planet a, Planet b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}
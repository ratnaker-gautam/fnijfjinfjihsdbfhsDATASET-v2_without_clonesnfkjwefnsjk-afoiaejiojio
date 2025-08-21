//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.674 // Gravitational constant

// Struct to hold planet data
typedef struct {
    double x, y, vx, vy, mass;
} Planet;

// Function to calculate gravitational force between two planets
double gravity(Planet p1, Planet p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dist = sqrt(dx*dx + dy*dy);
    return G * p1.mass * p2.mass / (dist*dist);
}

// Function to update planet positions and velocities based on gravitational forces
void update(Planet* planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i+1; j < num_planets; j++) {
            Planet p1 = planets[i];
            Planet p2 = planets[j];
            double fx = gravity(p1, p2) * (p2.x - p1.x) / p1.mass;
            double fy = gravity(p1, p2) * (p2.y - p1.y) / p1.mass;
            p1.vx += fx;
            p1.vy += fy;
            p2.vx -= fx;
            p2.vy -= fy;
        }
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
    }
}

// Function to print planet data
void print_planets(Planet* planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%lf, %lf) Mass: %lf\n", i+1, planets[i].x, planets[i].y, planets[i].mass);
    }
}

int main() {
    srand(time(NULL));

    // Initialize planets
    Planet planets[10];
    for (int i = 0; i < 10; i++) {
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].vx = (rand() % 100) - 50;
        planets[i].vy = (rand() % 100) - 50;
        planets[i].mass = rand() % 1000;
    }

    // Simulate for 1000 iterations
    for (int i = 0; i < 1000; i++) {
        printf("Iteration %d:\n", i+1);
        print_planets(planets, 10);
        update(planets, 10);
    }

    return 0;
}
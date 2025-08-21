//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Simulation time step
#define MAX_PLANETS 10

typedef struct {
    char name[20];
    double mass; // in kg
    double x; // position in meters
    double y; // position in meters
    double vx; // velocity in m/s
    double vy; // velocity in m/s
} Planet;

void compute_gravity(Planet* planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                    double ax = force * dx / (distance * planets[i].mass);
                    double ay = force * dy / (distance * planets[i].mass);
                    planets[i].vx += ax * TIME_STEP;
                    planets[i].vy += ay * TIME_STEP;
                }
            }
        }
    }
}

void update_planets(Planet* planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void print_planets(const Planet* planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("%s: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n",
               planets[i].name, planets[i].x, planets[i].y,
               planets[i].vx, planets[i].vy);
    }
}

int main() {
    Planet planets[MAX_PLANETS] = {
        {"Earth", 5.972e24, 0, 0, 0, 0},
        {"Moon", 7.348e22, 3.844e8, 0, 0, 1022},
        {"Mars", 6.417e23, 2.279e11, 0, 0, -24077},
        {"Venus", 4.867e24, 1.082e11, 0, 0, -35000},
        {"Jupiter", 1.898e27, 7.785e11, 0, 0, -13070},
        {"Saturn", 5.683e26, 1.433e12, 0, 0, -9700},
        {"Mercury", 3.301e23, 5.791e10, 0, 0, 47870},
        {"Neptune", 1.024e26, 4.503e12, 0, 0, -5400},
        {"Uranus", 8.681e25, 2.871e12, 0, 0, -6800},
        {"Pluto", 1.303e22, 5.906e12, 0, 0, -4700}
    };
    
    int num_planets = 10;
    double simulation_time = 10.0; // total simulation time in seconds
    int num_steps = (int)(simulation_time / TIME_STEP);
    
    for (int step = 0; step < num_steps; step++) {
        compute_gravity(planets, num_planets);
        update_planets(planets, num_planets);
        printf("Step %d:\n", step + 1);
        print_planets(planets, num_planets);
        printf("---------------------------------------------------------\n");
    }
    
    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>


#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 1.0  // time step in seconds
#define MAX_PLANETS 10 // maximum number of planets


typedef struct {
    char name[20];
    double mass;   // Mass of the planet in kg
    double x;      // x position in meters
    double y;      // y position in meters
    double vx;     // velocity in x direction in m/s
    double vy;     // velocity in y direction in m/s
} Planet;


void calculate_gravitational_forces(Planet* planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                
                // Calculate the acceleration due to gravitational force
                double ax = force * dx / (distance * planets[i].mass);
                double ay = force * dy / (distance * planets[i].mass);
                
                // Update velocities
                planets[i].vx += ax * TIME_STEP;
                planets[i].vy += ay * TIME_STEP;
            }
        }
    }
}


void update_positions(Planet* planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}


void print_planets(Planet* planets, int num_planets) {
    printf("\nCurrent positions and velocities of planets:\n");
    for (int i = 0; i < num_planets; i++) {
        printf("Planet: %-10s Position: (%.2f, %.2f) Velocity: (%.2f, %.2f)\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}


int main() {
    Planet planets[MAX_PLANETS];
    int num_planets = 0;

    // Define planets
    strcpy(planets[num_planets].name, "Earth");
    planets[num_planets].mass = 5.972e24; // kg
    planets[num_planets].x = 0; // m
    planets[num_planets].y = 0; // m
    planets[num_planets].vx = 0; // m/s
    planets[num_planets].vy = 0; // m/s
    num_planets++;

    strcpy(planets[num_planets].name, "Mars");
    planets[num_planets].mass = 6.4171e23; // kg
    planets[num_planets].x = 2.279e11; // m (1.5 AU)
    planets[num_planets].y = 0; // m
    planets[num_planets].vx = 0; // m/s
    planets[num_planets].vy = 24100; // m/s (example value)
    num_planets++;

    strcpy(planets[num_planets].name, "Venus");
    planets[num_planets].mass = 4.8675e24; // kg
    planets[num_planets].x = 1.082e11; // m (0.72 AU)
    planets[num_planets].y = 0; // m
    planets[num_planets].vx = 0; // m/s
    planets[num_planets].vy = 34400; // m/s (example value)
    num_planets++;

    // Simulation loop for a certain number of iterations
    for (int t = 0; t < 100; t++) { // simulate for 100 steps
        calculate_gravitational_forces(planets, num_planets);
        update_positions(planets, num_planets);
        print_planets(planets, num_planets);
    }

    return 0;
}
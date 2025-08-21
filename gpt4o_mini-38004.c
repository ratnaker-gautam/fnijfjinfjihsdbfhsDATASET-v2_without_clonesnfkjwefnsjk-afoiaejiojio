//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11   // Gravitational constant

typedef struct {
    char name[20];
    double mass;      // mass in kilograms
    double x, y;      // position coordinates
    double vx, vy;    // velocity components
} Planet;

void initialize_planets(Planet *planets, int num_planets) {
    // Example planets
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24;
    planets[0].x = 0.0;
    planets[0].y = 0.0;
    planets[0].vx = 0.0;
    planets[0].vy = 0.0;

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 6.4171e23;
    planets[1].x = 227.9e9;  // Distance from the sun in meters
    planets[1].y = 0.0;
    planets[1].vx = 0.0;
    planets[1].vy = 24000.0;

    strcpy(planets[2].name, "Venus");
    planets[2].mass = 4.8675e24;
    planets[2].x = 108.2e9;
    planets[2].y = 0.0;
    planets[2].vx = 0.0;
    planets[2].vy = 35000.0;
}

void calculate_gravity(Planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        double fx = 0.0, fy = 0.0;

        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = (G * planets[i].mass * planets[j].mass) / (r * r);

                fx += force * (dx / r);
                fy += force * (dy / r);
            }
        }

        // Update velocity based on force
        planets[i].vx += (fx / planets[i].mass) * dt;
        planets[i].vy += (fy / planets[i].mass) * dt;
    }
    
    for (int i = 0; i < num_planets; i++) {
        // Update position based on velocity
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

void print_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("%s -> Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
               planets[i].name,
               planets[i].x, planets[i].y,
               planets[i].vx, planets[i].vy);
    }
}

int main() {
    const int num_planets = 3;
    Planet planets[num_planets];
    double dt = 60.0; // Time step in seconds
    int num_steps = 100; // Number of simulation steps

    initialize_planets(planets, num_planets);

    for (int step = 0; step <= num_steps; step++) {
        printf("Step %d:\n", step);
        print_planets(planets, num_planets);
        calculate_gravity(planets, num_planets, dt);
        printf("\n");
    }

    return 0;
}
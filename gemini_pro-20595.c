//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in N m^2 kg^-2

// Define a planet
typedef struct {
    double mass; // Mass in kg
    double x; // X-coordinate in m
    double y; // Y-coordinate in m
    double vx; // X-velocity in m/s
    double vy; // Y-velocity in m/s
} Planet;

// Create an array of planets
Planet planets[] = {
    {5.972e24, 0, 0, 0, 0}, // Earth
    {7.348e22, 1e11, 0, 0, 1000}, // Moon
    {1.898e27, 0, 1e11, 1000, 0}, // Sun
};

// Update the positions and velocities of the planets
void update_planets(double dt) {
    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double r = sqrt(dx * dx + dy * dy);
            double F = G * planets[i].mass * planets[j].mass / (r * r);
            
            // Calculate the acceleration on each planet due to the other planet
            double ax = F * dx / r;
            double ay = F * dy / r;
            
            // Update the velocities of the planets
            planets[i].vx += ax * dt;
            planets[i].vy += ay * dt;
            planets[j].vx -= ax * dt;
            planets[j].vy -= ay * dt;
        }
    }

    // Update the positions of the planets
    for (int i = 0; i < 3; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Print the positions and velocities of the planets
void print_planets() {
    for (int i = 0; i < 3; i++) {
        printf("Planet %d: x = %e, y = %e, vx = %e, vy = %e\n", i, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

// Main function
int main() {
    // Initialize the time step
    double dt = 1000; // 1000 seconds

    // Update the planets for 100 time steps
    for (int i = 0; i < 100; i++) {
        update_planets(dt);
    }

    // Print the final positions and velocities of the planets
    print_planets();

    return 0;
}
//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
// Realistic C Planet Gravity Simulation Example

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11      // Gravitational constant (N m^2 / kg^2)

// Define the planet struct
typedef struct {
    double mass;      // Mass (kg)
    double radius;    // Radius (m)
    double x;         // X-coordinate (m)
    double y;         // Y-coordinate (m)
    double vx;        // X-velocity (m/s)
    double vy;        // Y-velocity (m/s)
} Planet;

// Initialize the planets
Planet planets[] = {
    {1.989e30, 6.371e6, 0.0, 0.0, 0.0, 0.0},  // Earth
    {5.684e24, 2.440e6, 3.844e8, 0.0, 0.0, 12200.0},  // Moon
    {1.899e27, 6.991e7, 5.79e10, 0.0, 0.0, 30000.0},  // Mars
};

// Calculate the force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the force
    double force = (G * p1->mass * p2->mass) / (distance * distance);

    // Calculate the unit vector
    double unit_vector_x = dx / distance;
    double unit_vector_y = dy / distance;

    // Calculate the force vector
    p1->vx += force * unit_vector_x / p1->mass;
    p1->vy += force * unit_vector_y / p1->mass;
    p2->vx -= force * unit_vector_x / p2->mass;
    p2->vy -= force * unit_vector_y / p2->mass;
}

// Update the positions and velocities of the planets
void update_planets(Planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            calculate_force(&planets[i], &planets[j]);
        }

        // Update the position
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Print the positions of the planets
void print_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y);
    }
}

// Main function
int main() {
    // Set the time step
    double dt = 600.0;  // 10 minutes

    // Simulate the planets for 1 hour
    for (int i = 0; i < 60 / dt; i++) {
        update_planets(planets, 3, dt);
    }

    // Print the final positions of the planets
    print_planets(planets, 3);

    return 0;
}
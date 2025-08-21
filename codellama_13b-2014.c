//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11
#define PI 3.14159

// Structure to represent a planet
struct planet {
    double mass;
    double radius;
    double x;
    double y;
    double z;
};

// Function to calculate the gravitational force between two planets
double calculate_force(struct planet p1, struct planet p2) {
    double distance = sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2) + pow(p1.z - p2.z, 2));
    double force = G * p1.mass * p2.mass / pow(distance, 2);
    return force;
}

// Function to simulate the gravitational interactions between all pairs of planets
void simulate_gravity(struct planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                struct planet p1 = planets[i];
                struct planet p2 = planets[j];
                double force = calculate_force(p1, p2);
                p1.x += force * (p2.x - p1.x) / p1.mass;
                p1.y += force * (p2.y - p1.y) / p1.mass;
                p1.z += force * (p2.z - p1.z) / p1.mass;
            }
        }
    }
}

// Function to print the final positions of all planets
void print_positions(struct planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        struct planet p = planets[i];
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, p.x, p.y, p.z);
    }
}

int main() {
    // Define the planets
    struct planet planets[3];
    planets[0].mass = 5.97237e24;
    planets[0].radius = 6371;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].z = 0;

    planets[1].mass = 1.98847e27;
    planets[1].radius = 6371;
    planets[1].x = 149597890;
    planets[1].y = 0;
    planets[1].z = 0;

    planets[2].mass = 317.828e23;
    planets[2].radius = 6371;
    planets[2].x = 287099240;
    planets[2].y = 0;
    planets[2].z = 0;

    // Simulate the gravitational interactions between the planets
    simulate_gravity(planets, 3);

    // Print the final positions of the planets
    print_positions(planets, 3);

    return 0;
}
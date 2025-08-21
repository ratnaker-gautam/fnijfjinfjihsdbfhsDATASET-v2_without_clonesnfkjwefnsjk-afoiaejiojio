//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to store planets
typedef struct planet {
    double x_pos;
    double y_pos;
    double z_pos;
    double velocity_x;
    double velocity_y;
    double velocity_z;
    double mass;
} Planet;

// Function to calculate gravitational force between two planets
double gravitational_force(double mass1, double mass2, double distance) {
    return ((mass1 * mass2) / (distance * distance));
}

// Function to calculate acceleration of a planet
double calculate_acceleration(double mass, double distance, double force) {
    return (force / mass);
}

// Function to update the position and velocity of a planet
void update_planet(Planet *p, Planet *q) {
    double distance = sqrt(pow(p->x_pos - q->x_pos, 2) + pow(p->y_pos - q->y_pos, 2) + pow(p->z_pos - q->z_pos, 2));
    double acceleration = calculate_acceleration(p->mass, distance, gravitational_force(p->mass, q->mass, distance));
    double velocity = sqrt(pow(p->velocity_x, 2) + pow(p->velocity_y, 2) + pow(p->velocity_z, 2));
    p->velocity_x += acceleration * cos(p->velocity_z) * velocity;
    p->velocity_y += acceleration * sin(p->velocity_z) * velocity;
    p->velocity_z += acceleration * sin(p->velocity_x) * velocity;
    p->x_pos += p->velocity_x * 1.0;
    p->y_pos += p->velocity_y * 1.0;
    p->z_pos += p->velocity_z * 1.0;
}

// Function to display the current positions and velocities of all planets
void display_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d:\n", i + 1);
        printf("Position:\n");
        printf("x = %f\n", planets[i].x_pos);
        printf("y = %f\n", planets[i].y_pos);
        printf("z = %f\n", planets[i].z_pos);
        printf("Velocity:\n");
        printf("x = %f\n", planets[i].velocity_x);
        printf("y = %f\n", planets[i].velocity_y);
        printf("z = %f\n", planets[i].velocity_z);
    }
}

int main() {
    // Define the number of planets in the system
    int num_planets = 8;

    // Create an array to store the planets
    Planet planets[num_planets];

    // Initialize the positions and velocities of the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].x_pos = 0.0;
        planets[i].y_pos = 0.0;
        planets[i].z_pos = 0.0;
        planets[i].velocity_x = 0.0;
        planets[i].velocity_y = 0.0;
        planets[i].velocity_z = 0.0;
        planets[i].mass = 1.0;
    }

    // Display the initial positions and velocities of the planets
    display_planets(planets, num_planets);

    // Loop for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Loop through all pairs of planets and update their positions and velocities
        for (int j = 0; j < num_planets; j++) {
            for (int k = j + 1; k < num_planets; k++) {
                update_planet(&planets[j], &planets[k]);
            }
        }

        // Display the updated positions and velocities of the planets
        display_planets(planets, num_planets);
    }

    return 0;
}
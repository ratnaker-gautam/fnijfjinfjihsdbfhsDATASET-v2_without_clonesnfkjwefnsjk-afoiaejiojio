//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11   // Gravitational constant
#define TIME_STEP 3600  // 1 hour in seconds
#define NUM_PLANETS 3   // Number of planets to simulate
#define SPACE_SIZE 1000000000 // Size of the space for the simulation

// Struct to represent a planet
typedef struct {
    char name[20];
    double mass;        // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // velocity in x, y, z directions
} Planet;

// Function to calculate the distance between two planets
double calculate_distance(Planet a, Planet b) {
    return sqrt(pow(b.position[0] - a.position[0], 2) +
                pow(b.position[1] - a.position[1], 2) +
                pow(b.position[2] - a.position[2], 2));
}

// Function to calculate gravitational force between two planets
void calculate_gravity(Planet *a, Planet *b) {
    double distance = calculate_distance(*a, *b);
    if (distance == 0) return; // Avoid division by zero

    double force = (G * a->mass * b->mass) / (distance * distance);
    double direction[3] = {
        (b->position[0] - a->position[0]) / distance,
        (b->position[1] - a->position[1]) / distance,
        (b->position[2] - a->position[2]) / distance
    };

    for (int i = 0; i < 3; i++) {
        a->velocity[i] += (force / a->mass) * direction[i] * TIME_STEP;
        b->velocity[i] -= (force / b->mass) * direction[i] * TIME_STEP; // Third law
    }
}

// Function to update the position of planets based on their velocities
void update_positions(Planet planets[], int num) {
    for (int i = 0; i < num; i++) {
        for (int j = 0; j < 3; j++) {
            planets[i].position[j] += planets[i].velocity[j] * TIME_STEP;
            // Keep planets within a predefined space boundary
            if (planets[i].position[j] < -SPACE_SIZE) planets[i].position[j] = -SPACE_SIZE;
            if (planets[i].position[j] > SPACE_SIZE) planets[i].position[j] = SPACE_SIZE;
        }
    }
}

// Function to print the state of the planets
void print_planets(Planet planets[], int num) {
    for (int i = 0; i < num; i++) {
        printf("Planet: %s | Position: (%.2f, %.2f, %.2f) | Velocity: (%.2f, %.2f, %.2f)\n",
            planets[i].name,
            planets[i].position[0], planets[i].position[1], planets[i].position[2],
            planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
    printf("\n");
}

// Main simulation function
int main() {
    srand(time(NULL)); // Seed for randomization

    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
        {"Mars", 6.417e23, {227.9e9, 0.0, 0.0}, {0.0, 24000, 0.0}}, // Initially moving
        {"Jupiter", 1.898e27, {778.5e9, 0.0, 0.0}, {0.0, 13000, 0.0}} // Initially moving
    };

    printf("Initial state of the planets:\n");
    print_planets(planets, NUM_PLANETS);

    // Main loop to simulate for a certain number of hours
    for (int hour = 0; hour < 240; hour++) { // Simulate for 240 hours
        // Calculate gravitational forces
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = i + 1; j < NUM_PLANETS; j++) {
                calculate_gravity(&planets[i], &planets[j]);
            }
        }
        // Update positions based on new velocities
        update_positions(planets, NUM_PLANETS);

        // Print the state of the planets after each hour
        printf("State after hour %d:\n", hour + 1);
        print_planets(planets, NUM_PLANETS);
    }

    return 0;
}
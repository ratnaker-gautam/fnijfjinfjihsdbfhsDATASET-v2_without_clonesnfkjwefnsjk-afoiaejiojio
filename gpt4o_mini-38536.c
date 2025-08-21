//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <math.h>
#include <stdbool.h>

// Define a structure for celestial bodies
typedef struct {
    char name[30];
    double mass; // in kilograms
    double x;    // x coordinate
    double y;    // y coordinate
} CelestialBody;

// Function to calculate the gravitational force between two bodies
double calculate_gravity(CelestialBody a, CelestialBody b) {
    const double G = 6.67430e-11; // Gravitational constant
    double distance = sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
    return (G * a.mass * b.mass) / (distance * distance);
}

// Function to simulate the gravitational interaction
void simulate_gravitational_interaction(CelestialBody a, CelestialBody b) {
    printf("In the cosmic dance of love between %s and %s:\n", a.name, b.name);
    
    double force = calculate_gravity(a, b);
    printf("The gravitational force pulling them together is: %.5e N\n", force);
    
    // For this simulation, we'll represent the drawn-out connection between them
    printf("Oh, how the universe conspired to bring them closer...\n\n");
}

// Function to display the details of celestial bodies artistically
void display_celestial_bodies(CelestialBody bodies[], int count) {
    printf("Under the endless sky, %d majestic souls drift:\n", count);
    for (int i = 0; i < count; i++) {
        printf("   - %s: Mass = %.2e kg, Position = (%.2f, %.2f)\n", 
            bodies[i].name, bodies[i].mass, bodies[i].x, bodies[i].y);
    }
}

// The heart of our simulation, where celestial bodies will meet
void run_simulation() {
    CelestialBody bodies[2] = {
        { "Venus", 4.867e24, 0.0, 0.0 }, // the first body
        { "Earth", 5.972e24, 1.0, 0.0 }   // the second body
    };

    display_celestial_bodies(bodies, 2);

    simulate_gravitational_interaction(bodies[0], bodies[1]);

    printf("As their orbits entwine, one cannot help but feel the pull...\n");
    printf("A bond stronger than gravity itself...\n");
    printf("They may drift in the cosmos, but their fates are forever intertwined.\n");
}

int main() {
    printf("Welcome to the Romantic Planet Gravity Simulation!\n");
    printf("Where celestial bodies communicate through the force of love...\n\n");

    run_simulation();

    printf("\nAnd as they continue their eternal dance, remember:\n");
    printf("In the vast expanse, love conquers all!\n");

    return 0;
}
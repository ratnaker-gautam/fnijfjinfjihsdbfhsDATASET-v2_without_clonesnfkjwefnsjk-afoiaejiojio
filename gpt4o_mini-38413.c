//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: grateful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant (m^3 kg^-1 s^-2)

typedef struct {
    char name[20];
    double mass; // in kg
    double radius; // in meters
    double x; // position x-coordinate
    double y; // position y-coordinate
} Planet;

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double distance_squared = pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2);
    double distance = sqrt(distance_squared);
    if (distance == 0) return 0; // Prevent division by zero

    return G * (p1->mass * p2->mass) / distance_squared;
}

void display_planet_info(Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Mass: %.2e kg\n", planet->mass);
    printf("Radius: %.2f m\n", planet->radius);
    printf("Position: (%.2f, %.2f)\n\n", planet->x, planet->y);
}

int main() {
    // Create some majestic planets
    Planet earth = {"Earth", 5.972e24, 6371000, 0, 0}; // Mass and radius
    Planet mars = {"Mars", 0.64171e24, 3389500, 225000000, 0}; // Position in meters
    Planet jupiter = {"Jupiter", 1.898e27, 69911000, 778500000, 0};

    // Array of planets for easy management
    Planet planets[] = {earth, mars, jupiter};
    int planet_count = sizeof(planets) / sizeof(planets[0]);

    // Displaying planet information
    for (int i = 0; i < planet_count; i++) {
        display_planet_info(&planets[i]);
    }

    // Calculate and display gravitational forces
    printf("Gravitational Forces between Planets:\n");
    for (int i = 0; i < planet_count; i++) {
        for (int j = i + 1; j < planet_count; j++) {
            double force = calculate_gravitational_force(&planets[i], &planets[j]);
            printf("Force between %s and %s: %.2e N\n", planets[i].name, planets[j].name, force);
        }
    }

    // Graciously ending program
    printf("\nThank you for running the Gravity Simulation!\n");
    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant

typedef struct {
    char name[30];
    double mass;      // in kg
    double x;         // x position in meters
    double y;         // y position in meters
} Planet;

void initializePlanet(Planet *planet, const char *name, double mass, double x, double y) {
    snprintf(planet->name, sizeof(planet->name), "%s", name);
    planet->mass = mass;
    planet->x = x;
    planet->y = y;
}

double calculateDistance(Planet *p1, Planet *p2) {
    return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

double calculateGravitationalForce(Planet *p1, Planet *p2) {
    double distance = calculateDistance(p1, p2);
    if (distance == 0) {
        printf("Cannot calculate gravitational force due to zero distance!\n");
        return 0;
    }
    return (G * p1->mass * p2->mass) / (distance * distance);
}

void printPlanetInfo(Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Mass: %.2e kg\n", planet->mass);
    printf("Position: (%.2f m, %.2f m)\n", planet->x, planet->y);
}

void simulateGravitationalInteraction(Planet *p1, Planet *p2) {
    double force = calculateGravitationalForce(p1, p2);
    double distance = calculateDistance(p1, p2);
    
    printf("\nGravitational Interaction:\n");
    printf("Distance between %s and %s: %.2f m\n", p1->name, p2->name, distance);
    printf("Gravitational Force between %s and %s: %.2e N\n", p1->name, p2->name, force);
}

int main() {
    Planet earth, mars;

    initializePlanet(&earth, "Earth", 5.972e24, 0.0, 0.0); // Mass in kg, coordinates in meters
    initializePlanet(&mars, "Mars", 6.417e23, 2.279e11, 0.0); // Mars is around 227.9 million km from Earth

    printPlanetInfo(&earth);
    printPlanetInfo(&mars);

    simulateGravitationalInteraction(&earth, &mars);

    return 0;
}
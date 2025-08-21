//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define G 6.67430e-11 // Gravitational constant

typedef struct {
    char name[50];
    double mass; // in kg
    double radius; // in meters
    double x; // x position in meters
    double y; // y position in meters
} Planet;

typedef struct {
    Planet *planetA;
    Planet *planetB;
    double distance;
    double gravitationalForce;
} GravityInteraction;

// Function prototypes
void initializePlanet(Planet *planet, const char *name, double mass, double radius, double x, double y);
double calculateDistance(Planet *p1, Planet *p2);
double calculateGravitationalForce(Planet *p1, Planet *p2);
void printPlanetInfo(Planet *planet);
void printInteractionInfo(GravityInteraction *interaction);

int main() {
    printf("Ah, Watson! It seems we have a gravity simulation to unravel.\n");

    // Initialize planets: Earth and Mars
    Planet earth, mars;
    initializePlanet(&earth, "Earth", 5.972e24, 6371e3, 0.0, 0.0);
    initializePlanet(&mars, "Mars", 6.4171e23, 3389.5e3, 225e9, 0.0); // Mars at 225 million km from Earth

    // Calculate gravity interaction
    double distance = calculateDistance(&earth, &mars);
    double force = calculateGravitationalForce(&earth, &mars);

    // Display planet information
    printPlanetInfo(&earth);
    printPlanetInfo(&mars);

    // Create and display gravity interaction information
    GravityInteraction interaction = {&earth, &mars, distance, force};
    printInteractionInfo(&interaction);

    return 0;
}

void initializePlanet(Planet *planet, const char *name, double mass, double radius, double x, double y) {
    strncpy(planet->name, name, sizeof(planet->name) - 1);
    planet->mass = mass;
    planet->radius = radius;
    planet->x = x;
    planet->y = y;
    printf("Planet %s initialized with mass: %.2e kg, radius: %.2f m at coordinates (%.1f, %.1f).\n",
           planet->name, planet->mass, planet->radius, planet->x, planet->y);
}

double calculateDistance(Planet *p1, Planet *p2) {
    return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

double calculateGravitationalForce(Planet *p1, Planet *p2) {
    double distance = calculateDistance(p1, p2);
    return (G * p1->mass * p2->mass) / (distance * distance);
}

void printPlanetInfo(Planet *planet) {
    printf("This is %s:\n", planet->name);
    printf("Mass: %.2e kg\n", planet->mass);
    printf("Radius: %.2f m\n", planet->radius);
    printf("Location: (%.1f, %.1f)\n\n", planet->x, planet->y);
}

void printInteractionInfo(GravityInteraction *interaction) {
    printf("Ah, look at this intriguing gravitational interaction:\n");
    printf("Between %s and %s:\n", interaction->planetA->name, interaction->planetB->name);
    printf("Distance: %.2f m\n", interaction->distance);
    printf("Gravitational Force: %.2e N\n", interaction->gravitationalForce);
    printf("Elementary physics paints a curious picture!\n");
}
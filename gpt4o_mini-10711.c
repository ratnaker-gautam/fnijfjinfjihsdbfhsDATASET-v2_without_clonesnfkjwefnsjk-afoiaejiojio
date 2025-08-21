//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11  // Gravitational constant in m^3 kg^-1 s^-2
#define PI 3.14159265

typedef struct {
    char name[30];
    double mass;      // in kg
    double radius;    // in meters
    double x;         // x coordinate
    double y;         // y coordinate
} CelestialBody;

void initializeBody(CelestialBody *body, const char *name, double mass, double radius, double x, double y) {
    snprintf(body->name, sizeof(body->name), "%s", name);
    body->mass = mass;
    body->radius = radius;
    body->x = x;
    body->y = y;
}

double calculateDistance(CelestialBody body1, CelestialBody body2) {
    return sqrt(pow(body2.x - body1.x, 2) + pow(body2.y - body1.y, 2));
}

double calculateGravitationalForce(CelestialBody body1, CelestialBody body2) {
    double distance = calculateDistance(body1, body2);
    if (distance == 0) return 0; // Avoid division by zero
    return (G * body1.mass * body2.mass) / (distance * distance);
}

void displayDetails(CelestialBody body) {
    printf("In the twilight of Elysium, we behold: \n");
    printf("Celestial Body: %s\n", body.name);
    printf("Mass: %.2e kg\n", body.mass);
    printf("Radius: %.2f m\n", body.radius);
    printf("Position: (%.2f, %.2f)\n", body.x, body.y);
    printf("\n");
}

void displayGravitationalInteraction(CelestialBody body1, CelestialBody body2) {
    double force = calculateGravitationalForce(body1, body2);
    printf("As the stars twinkle and whisper, the gravitational force between %s and %s caresses them with strength: %.2e N\n", body1.name, body2.name, force);
}

int main() {
    printf("Under the shimmering skies of Elysium, a cosmic dance unfolds...\n\n");

    CelestialBody star, planet, moon;

    // Initialize celestial bodies
    initializeBody(&star, "Elysium's Heart Star", 1.989e30, 695700000, 0, 0); // Sun-like star
    initializeBody(&planet, "Celestia", 5.972e24, 6371000, 1.5e11, 0); // Earth-like planet
    initializeBody(&moon, "Luna", 7.35e22, 1737100, 1.5e11 + 3.84e8, 0); // Moon
    
    // Display details of celestial bodies
    displayDetails(star);
    displayDetails(planet);
    displayDetails(moon);

    // Show interactions
    printf("As the moonlight bathes Celestia, the cosmic ballet of gravity plays...\n\n");
    displayGravitationalInteraction(star, planet);
    displayGravitationalInteraction(planet, moon);

    printf("\nIn this realm of affection, the gravitational embrace continues...\n");
    printf("Let the dance of the celestial bodies never cease...\n");
    
    return 0;
}
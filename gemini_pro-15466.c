//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: inquisitive
// Embark on a celestial adventure with this C simulation of our Solar System!

// For our celestial ballet, we need:
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Defining celestial constants
#define AU 149597870.7 // Earth's mean distance to the Sun in kilometers
#define DAY 24 * 60 * 60 // Number of seconds in a day
#define GRAVITATIONAL_CONSTANT 6.67408e-11 // Gravitational constant in N m^2 kg^-2

// Let's introduce our celestial bodies
typedef struct {
    double mass; // Mass in Earth masses
    double x; // Position in AU, x = 1 is 1 AU from the Sun
    double y; // Position in AU, y = 0 is on the x-axis
    double vx; // Velocity in AU/day
    double vy; // Velocity in AU/day
} Body;

// Our celestial entourage
Body sun = {332946.0, 0.0, 0.0, 0.0, 0.0};
Body earth = {1.0, 1.0, 0.0, 0.0, 2 * M_PI};
Body mars = {0.64171, 1.52366231, 0.0, 0.0, 2 * M_PI * 1.8808476};

// A function to calculate the force between two bodies
void calculateForce(Body *body1, Body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);
    double force = GRAVITATIONAL_CONSTANT * body1->mass * body2->mass / (distance * distance);
    body1->vx += force * dx / distance / body1->mass * DAY;
    body1->vy += force * dy / distance / body1->mass * DAY;
    body2->vx -= force * dx / distance / body2->mass * DAY;
    body2->vy -= force * dy / distance / body2->mass * DAY;
}

// The timekeeper for our celestial dance
int main() {
    // Let's run this simulation for a year
    for (int day = 0; day < 365; day++) {
        calculateForce(&sun, &earth);
        calculateForce(&sun, &mars);
        calculateForce(&earth, &mars);
        
        // Updating the celestial positions
        earth.x += earth.vx * DAY / AU;
        earth.y += earth.vy * DAY / AU;
        mars.x += mars.vx * DAY / AU;
        mars.y += mars.vy * DAY / AU;
        
        // Let's see where our planets are
        printf("Day %d:\n", day);
        printf("Earth: (%.2f, %.2f)\n", earth.x, earth.y);
        printf("Mars: (%.2f, %.2f)\n\n", mars.x, mars.y);
    }
    
    return 0;
}
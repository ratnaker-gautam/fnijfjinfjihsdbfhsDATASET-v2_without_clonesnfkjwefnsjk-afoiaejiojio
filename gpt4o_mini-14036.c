//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define EARTH_MASS 5.972e24 // Mass of Earth in kg
#define MOON_MASS 7.34767309e22 // Mass of Moon in kg
#define TIME_STEP 1 // seconds
#define SIMULATION_PERIOD 3600 // seconds

typedef struct {
    double mass; // Mass of the celestial body
    double x;    // X position in meters
    double y;    // Y position in meters
    double vx;   // X velocity in m/s
    double vy;   // Y velocity in m/s
} CelestialBody;

void update_velocity(CelestialBody* body, double ax, double ay) {
    body->vx += ax * TIME_STEP;
    body->vy += ay * TIME_STEP;
}

void update_position(CelestialBody* body) {
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;
}

double distance(CelestialBody* body1, CelestialBody* body2) {
    return sqrt(pow(body2->x - body1->x, 2) + pow(body2->y - body1->y, 2));
}

void apply_gravity(CelestialBody* body1, CelestialBody* body2) {
    double dist = distance(body1, body2);
    if (dist > 0) {
        double force = G * (body1->mass * body2->mass) / (dist * dist);
        double ax = force * (body2->x - body1->x) / (body1->mass * dist);
        double ay = force * (body2->y - body1->y) / (body1->mass * dist);
        update_velocity(body1, ax, ay);
    }
}

void print_position(CelestialBody* body) {
    printf("Mass: %.2e kg | Position: (%.2f, %.2f) m | Velocity: (%.2f, %.2f) m/s\n",
           body->mass, body->x, body->y, body->vx, body->vy);
}

int main() {
    CelestialBody earth = {EARTH_MASS, 0, 0, 0, 0}; // Earth at the origin
    CelestialBody moon = {MOON_MASS, 384400000, 0, 0, 1022}; // Moon initial position & velocity

    printf("Gravity Simulation\n");
    printf("Initial States:\n");
    print_position(&earth);
    print_position(&moon);
    printf("\n");

    for (int t = 0; t < SIMULATION_PERIOD; t += TIME_STEP) {
        apply_gravity(&earth, &moon);
        apply_gravity(&moon, &earth);
        
        update_position(&earth);
        update_position(&moon);
        
        if (t % 60 == 0 || t == 0) { // Print every minute
            printf("Time: %.2f minutes\n", t / 60.0);
            print_position(&earth);
            print_position(&moon);
            printf("\n");
        }
        
        usleep(100000); // Simulate a delay for more user-friendly output
    }

    return 0;
}
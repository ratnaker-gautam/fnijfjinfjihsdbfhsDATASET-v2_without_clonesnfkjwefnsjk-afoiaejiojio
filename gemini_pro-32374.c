//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define M_SUN 1.989e30 // Mass of the Sun (kg)
#define M_EARTH 5.972e24 // Mass of the Earth (kg)
#define M_MOON 7.348e22 // Mass of the Moon (kg)
#define T_DAY 86400 // Number of seconds in a day
#define AU 149.6e9 // Astronomical unit (m)
#define TIME_STEP 3600 // Simulation time step (s)

// Structures
typedef struct {
    double mass; // Mass (kg)
    double x; // X position (m)
    double y; // Y position (m)
    double z; // Z position (m)
    double vx; // X velocity (m/s)
    double vy; // Y velocity (m/s)
    double vz; // Z velocity (m/s)
} CelestialBody;

// Functions
double distance(CelestialBody* a, CelestialBody* b);
double gravitationalForce(CelestialBody* a, CelestialBody* b);
void updateVelocity(CelestialBody* a, CelestialBody* b, double dt);
void updatePosition(CelestialBody* a, double dt);

// Main function
int main() {
    // Initialize the celestial bodies
    CelestialBody sun = {M_SUN, 0, 0, 0, 0, 0, 0};
    CelestialBody earth = {M_EARTH, 1 * AU, 0, 0, 0, 29.78 * AU / T_DAY, 0};
    CelestialBody moon = {M_MOON, 1 * AU, -1e8, 0, 0, 0, 1.022 * AU / T_DAY};

    // Set the initial time
    double time = 0;

    // Run the simulation for a specified number of days
    int num_days = 365;
    while (time < num_days * T_DAY) {
        // Calculate the gravitational forces between the celestial bodies
        double f_sun_earth = gravitationalForce(&sun, &earth);
        double f_sun_moon = gravitationalForce(&sun, &moon);
        double f_earth_sun = gravitationalForce(&earth, &sun);
        double f_earth_moon = gravitationalForce(&earth, &moon);
        double f_moon_sun = gravitationalForce(&moon, &sun);
        double f_moon_earth = gravitationalForce(&moon, &earth);

        // Update the velocities of the celestial bodies
        updateVelocity(&earth, &sun, f_earth_sun / earth.mass * TIME_STEP);
        updateVelocity(&earth, &moon, f_earth_moon / earth.mass * TIME_STEP);
        updateVelocity(&moon, &sun, f_moon_sun / moon.mass * TIME_STEP);
        updateVelocity(&moon, &earth, f_moon_earth / moon.mass * TIME_STEP);

        // Update the positions of the celestial bodies
        updatePosition(&earth, TIME_STEP);
        updatePosition(&moon, TIME_STEP);

        // Print the positions of the celestial bodies
        printf("Time: %.1f days\n", time / T_DAY);
        printf("Earth position: (%.2f, %.2f, %.2f) AU\n", earth.x / AU, earth.y / AU, earth.z / AU);
        printf("Moon position: (%.2f, %.2f, %.2f) AU\n", moon.x / AU, moon.y / AU, moon.z / AU);
        printf("\n");

        // Increment the time
        time += TIME_STEP;
    }

    return 0;
}

// Calculates the distance between two celestial bodies
double distance(CelestialBody* a, CelestialBody* b) {
    return sqrt(pow(b->x - a->x, 2) + pow(b->y - a->y, 2) + pow(b->z - a->z, 2));
}

// Calculates the gravitational force between two celestial bodies
double gravitationalForce(CelestialBody* a, CelestialBody* b) {
    return G * a->mass * b->mass / pow(distance(a, b), 2);
}

// Updates the velocity of a celestial body due to the gravitational force of another celestial body
void updateVelocity(CelestialBody* a, CelestialBody* b, double dt) {
    double force = gravitationalForce(a, b);
    a->vx += force * (b->x - a->x) / a->mass * dt;
    a->vy += force * (b->y - a->y) / a->mass * dt;
    a->vz += force * (b->z - a->z) / a->mass * dt;
}

// Updates the position of a celestial body based on its velocity
void updatePosition(CelestialBody* a, double dt) {
    a->x += a->vx * dt;
    a->y += a->vy * dt;
    a->z += a->vz * dt;
}
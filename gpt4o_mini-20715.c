//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_Celestial_Bodies 8
#define SIMULATION_TIME 1000 // in milliseconds
#define G 6.67430e-11 // gravitational constant

typedef struct {
    char name[20];
    double mass; // in kg
    double radius; // in meters
    double distanceFromSun; // in meters
    double speed; // in m/s
    double angle; // in radians
    double angularSpeed; // in rad/s
} CelestialBody;

void initializeSolarSystem(CelestialBody *bodies) {
    // Initial properties of celestial bodies
    strcpy(bodies[0].name, "Mercury");
    bodies[0].mass = 3.3011e23;
    bodies[0].radius = 2439.7e3;
    bodies[0].distanceFromSun = 5.791e10;
    bodies[0].angularSpeed = 4.74e-6; // orbital speed

    strcpy(bodies[1].name, "Venus");
    bodies[1].mass = 4.8675e24;
    bodies[1].radius = 6051.8e3;
    bodies[1].distanceFromSun = 1.082e11;
    bodies[1].angularSpeed = 3.50e-7;

    strcpy(bodies[2].name, "Earth");
    bodies[2].mass = 5.97219e24;
    bodies[2].radius = 6371e3;
    bodies[2].distanceFromSun = 1.496e11;
    bodies[2].angularSpeed = 2.98e-7;

    strcpy(bodies[3].name, "Mars");
    bodies[3].mass = 6.4171e23;
    bodies[3].radius = 3389.5e3;
    bodies[3].distanceFromSun = 2.279e11;
    bodies[3].angularSpeed = 2.41e-7;

    strcpy(bodies[4].name, "Jupiter");
    bodies[4].mass = 1.8982e27;
    bodies[4].radius = 69911e3;
    bodies[4].distanceFromSun = 7.785e11;
    bodies[4].angularSpeed = 1.31e-7;

    strcpy(bodies[5].name, "Saturn");
    bodies[5].mass = 5.6834e26;
    bodies[5].radius = 58232e3;
    bodies[5].distanceFromSun = 1.429e12;
    bodies[5].angularSpeed = 9.69e-8;

    strcpy(bodies[6].name, "Uranus");
    bodies[6].mass = 8.6810e25;
    bodies[6].radius = 25362e3;
    bodies[6].distanceFromSun = 2.871e12;
    bodies[6].angularSpeed = 6.82e-8;

    strcpy(bodies[7].name, "Neptune");
    bodies[7].mass = 1.02413e26;
    bodies[7].radius = 24622e3;
    bodies[7].distanceFromSun = 4.495e12;
    bodies[7].angularSpeed = 5.43e-8;
}

void simulateSolarSystem(CelestialBody *bodies) {
    for (int t = 0; t < SIMULATION_TIME; t += 100) {
        printf("\n=== Solar System Simulation Time: %d ms ===\n", t);
        for (int i = 0; i < NUM_Celestial_Bodies; i++) {
            // Update the angle based on the angular speed
            bodies[i].angle += bodies[i].angularSpeed * (100 / 1000.0); // Convert ms to seconds
            // Calculate new position (this is a simplification)
            double x_pos = bodies[i].distanceFromSun * cos(bodies[i].angle);
            double y_pos = bodies[i].distanceFromSun * sin(bodies[i].angle);
            printf("%s -> Position: (%.2f m, %.2f m)\n", bodies[i].name, x_pos, y_pos);
            usleep(100 * 1000); // Sleep for 100 ms
        }
    }
}

int main() {
    CelestialBody solarSystem[NUM_Celestial_Bodies];
    
    printf("Initializing the Solar System...\n");
    initializeSolarSystem(solarSystem);
    
    printf("Simulation is starting...\n");
    simulateSolarSystem(solarSystem);
    
    printf("Simulation Complete! Thanks for exploring the universe!\n");
    return 0;
}
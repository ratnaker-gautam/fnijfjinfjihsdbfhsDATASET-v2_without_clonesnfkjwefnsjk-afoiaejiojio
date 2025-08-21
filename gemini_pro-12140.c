//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define DT 0.001 // Time step (s)

// Structure to represent a celestial body
typedef struct {
    double mass; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double z; // Z-coordinate (m)
    double vx; // X-component of velocity (m/s)
    double vy; // Y-component of velocity (m/s)
    double vz; // Z-component of velocity (m/s)
} CelestialBody;

// Function to calculate the gravitational force between two celestial bodies
void calculateGravitationalForce(CelestialBody *body1, CelestialBody *body2) {
    // Calculate the distance between the two bodies
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double dz = body2->z - body1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double force = G * body1->mass * body2->mass / (distance * distance);

    // Calculate the unit vector pointing from body1 to body2
    double unit_vector_x = dx / distance;
    double unit_vector_y = dy / distance;
    double unit_vector_z = dz / distance;

    // Calculate the gravitational force vector acting on body1
    body1->vx += force * unit_vector_x * DT;
    body1->vy += force * unit_vector_y * DT;
    body1->vz += force * unit_vector_z * DT;

    // Calculate the gravitational force vector acting on body2
    body2->vx -= force * unit_vector_x * DT;
    body2->vy -= force * unit_vector_y * DT;
    body2->vz -= force * unit_vector_z * DT;
}

// Function to update the position and velocity of a celestial body
void updateCelestialBody(CelestialBody *body) {
    // Update the position
    body->x += body->vx * DT;
    body->y += body->vy * DT;
    body->z += body->vz * DT;

    // Update the velocity
    body->vx += 0.0;
    body->vy += 0.0;
    body->vz += 0.0;
}

// Main function
int main() {
    // Define the celestial bodies
    CelestialBody sun = {
        .mass = 1.989e30, // Mass of the Sun (kg)
        .x = 0.0, // X-coordinate of the Sun (m)
        .y = 0.0, // Y-coordinate of the Sun (m)
        .z = 0.0, // Z-coordinate of the Sun (m)
        .vx = 0.0, // X-component of the Sun's velocity (m/s)
        .vy = 0.0, // Y-component of the Sun's velocity (m/s)
        .vz = 0.0  // Z-component of the Sun's velocity (m/s)
    };

    CelestialBody earth = {
        .mass = 5.972e24, // Mass of the Earth (kg)
        .x = 1.5e11, // X-coordinate of the Earth (m)
        .y = 0.0, // Y-coordinate of the Earth (m)
        .z = 0.0, // Z-coordinate of the Earth (m)
        .vx = 0.0, // X-component of the Earth's velocity (m/s)
        .vy = 30000.0, // Y-component of the Earth's velocity (m/s)
        .vz = 0.0  // Z-component of the Earth's velocity (m/s)
    };

    // Simulate the motion of the celestial bodies for 100 seconds
    for (double t = 0.0; t < 100.0; t += DT) {
        // Calculate the gravitational force between the Sun and the Earth
        calculateGravitationalForce(&sun, &earth);

        // Update the position and velocity of the celestial bodies
        updateCelestialBody(&sun);
        updateCelestialBody(&earth);

        // Print the position of the Earth
        printf("Time: %.2f\n", t);
        printf("Earth's X-coordinate: %.2f m\n", earth.x);
        printf("Earth's Y-coordinate: %.2f m\n", earth.y);
        printf("Earth's Z-coordinate: %.2f m\n\n", earth.z);
    }

    return 0;
}
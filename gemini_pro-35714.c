//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define GRAVITY 9.81
#define DT 0.01
#define T_MAX 10.0

// Define the particle structure
typedef struct {
    double x, y;  // Position (m)
    double vx, vy;  // Velocity (m/s)
    double mass;  // Mass (kg)
} Particle;

// Initialize the particles
Particle p1 = {0.0, 0.0, 0.0, 0.0, 1.0};
Particle p2 = {1.0, 0.0, 0.0, 0.0, 2.0};

// Main simulation loop
int main() {
    // Open a file to store the data
    FILE *fp = fopen("data.csv", "w");

    // Print the initial conditions
    fprintf(fp, "Time, x1, y1, x2, y2\n");
    fprintf(fp, "0.0, %f, %f, %f, %f\n", p1.x, p1.y, p2.x, p2.y);

    // Update the particles' positions and velocities
    for (double t = DT; t <= T_MAX; t += DT) {
        // Calculate the gravitational force between the particles
        double f = GRAVITY * p1.mass * p2.mass / pow(hypot(p1.x - p2.x, p1.y - p2.y), 3);

        // Update the particles' accelerations
        double a1x = f / p1.mass;
        double a1y = -f / p1.mass;
        double a2x = -f / p2.mass;
        double a2y = f / p2.mass;

        // Update the particles' velocities
        p1.vx += a1x * DT;
        p1.vy += a1y * DT;
        p2.vx += a2x * DT;
        p2.vy += a2y * DT;

        // Update the particles' positions
        p1.x += p1.vx * DT;
        p1.y += p1.vy * DT;
        p2.x += p2.vx * DT;
        p2.y += p2.vy * DT;

        // Print the data
        fprintf(fp, "%.2f, %f, %f, %f, %f\n", t, p1.x, p1.y, p2.x, p2.y);
    }

    // Close the file
    fclose(fp);

    return 0;
}
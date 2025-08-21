//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)

typedef struct {
    double mass;     // Mass (kg)
    double x;        // X-coordinate (m)
    double y;        // Y-coordinate (m)
    double vx;       // X-velocity (m/s)
    double vy;       // Y-velocity (m/s)
} Planet;

int main() {
    // Initialize planets
    Planet planets[] = {
        {1e24, 0.0, 0.0, 0.0, 0.0}, // Sun
        {5.972e24, 1e11, 0.0, 0.0, 29.78e3}, // Earth
        {1.899e27, 1.5e11, 0.0, 0.0, 12.44e3}, // Jupiter
        {5.685e26, 2.4e11, 0.0, 0.0, 9.69e3}, // Saturn
        {8.683e25, 4.5e11, 0.0, 0.0, 6.80e3}, // Uranus
        {1.024e26, 7.7e11, 0.0, 0.0, 5.43e3} // Neptune
    };

    const int num_planets = sizeof(planets) / sizeof(Planet);

    // Time step (s)
    const double dt = 1000;

    // Simulation time (s)
    const double t_max = 1e8;

    // Open file for writing data
    FILE *fp = fopen("gravity_simulation.csv", "w");

    // Write header
    fprintf(fp, "Time,X1,Y1,X2,Y2,X3,Y3,X4,Y4,X5,Y5,X6,Y6\n");

    // Run simulation
    for (double t = 0.0; t < t_max; t += dt) {
        // Calculate gravitational forces
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                // Calculate distance between planets
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double r = sqrt(dx * dx + dy * dy);

                // Calculate gravitational force
                double F = G * planets[i].mass * planets[j].mass / (r * r);

                // Calculate acceleration
                double ax = F * dx / r;
                double ay = F * dy / r;

                // Update velocities
                planets[i].vx += ax * dt;
                planets[i].vy += ay * dt;
                planets[j].vx -= ax * dt;
                planets[j].vy -= ay * dt;
            }
        }

        // Update positions
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
        }

        // Write data to file
        fprintf(fp, "%.1lf,", t);
        for (int i = 0; i < num_planets; i++) {
            fprintf(fp, "%.1lf,%.1lf,", planets[i].x, planets[i].y);
        }
        fprintf(fp, "\n");
    }

    // Close file
    fclose(fp);

    return 0;
}
//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n_particles = 100;
    double mass = 1.0;
    double charge = 1.0;
    double x_init[n_particles];
    double y_init[n_particles];
    double z_init[n_particles];
    double v_init[n_particles][3];
    double a_init[n_particles][3];
    double t = 0.0;
    double dt = 0.001;
    double force[n_particles][3];

    // Initialize particle positions and velocities
    for (int i = 0; i < n_particles; i++) {
        x_init[i] = rand() % 1000;
        y_init[i] = rand() % 1000;
        z_init[i] = rand() % 1000;
        v_init[i][0] = rand() % 100;
        v_init[i][1] = rand() % 100;
        v_init[i][2] = rand() % 100;
    }

    // Calculate forces on each particle
    while (t < 10.0) {
        for (int i = 0; i < n_particles; i++) {
            force[i][0] = 0.0;
            force[i][1] = 0.0;
            force[i][2] = 0.0;
            for (int j = 0; j < n_particles; j++) {
                if (i != j) {
                    double dx = x_init[i] - x_init[j];
                    double dy = y_init[i] - y_init[j];
                    double dz = z_init[i] - z_init[j];
                    double distance = sqrt(dx * dx + dy * dy + dz * dz);
                    double force_strength = (charge * charge) / distance;
                    force[i][0] += force_strength * dx / distance;
                    force[i][1] += force_strength * dy / distance;
                    force[i][2] += force_strength * dz / distance;
                }
            }
        }

        // Update particle accelerations
        for (int i = 0; i < n_particles; i++) {
            a_init[i][0] = force[i][0] / mass;
            a_init[i][1] = force[i][1] / mass;
            a_init[i][2] = force[i][2] / mass;
        }

        // Update particle positions and velocities
        for (int i = 0; i < n_particles; i++) {
            x_init[i] += v_init[i][0] * dt + 0.5 * a_init[i][0] * dt * dt;
            y_init[i] += v_init[i][1] * dt + 0.5 * a_init[i][1] * dt * dt;
            z_init[i] += v_init[i][2] * dt + 0.5 * a_init[i][2] * dt * dt;
            v_init[i][0] += 0.5 * a_init[i][0] * dt;
            v_init[i][1] += 0.5 * a_init[i][1] * dt;
            v_init[i][2] += 0.5 * a_init[i][2] * dt;
        }

        t += dt;
    }

    return 0;
}
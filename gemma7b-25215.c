//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: surprised
#include <stdio.h>
#include <math.h>

#define GRAVITY 9.80665

void main()
{
    int n_particles = 100;
    double mass_per_particle = 1.0e-3;
    double x_initial[n_particles];
    double y_initial[n_particles];
    double z_initial[n_particles];
    double v_x_initial[n_particles];
    double v_y_initial[n_particles];
    double v_z_initial[n_particles];

    // Initialize particle positions and velocities
    for (int i = 0; i < n_particles; i++)
    {
        x_initial[i] = rand() % 1000;
        y_initial[i] = rand() % 1000;
        z_initial[i] = rand() % 1000;

        v_x_initial[i] = rand() % 10;
        v_y_initial[i] = rand() % 10;
        v_z_initial[i] = rand() % 10;
    }

    // Calculate gravitational force between particles
    double force_x[n_particles];
    double force_y[n_particles];
    double force_z[n_particles];

    for (int i = 0; i < n_particles; i++)
    {
        for (int j = 0; j < n_particles; j++)
        {
            if (i != j)
            {
                double dx = x_initial[i] - x_initial[j];
                double dy = y_initial[i] - y_initial[j];
                double dz = z_initial[i] - z_initial[j];

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force_strength = GRAVITY * mass_per_particle * mass_per_particle / distance;

                force_x[i] += force_strength * dx / distance;
                force_y[i] += force_strength * dy / distance;
                force_z[i] += force_strength * dz / distance;
            }
        }
    }

    // Update particle velocities based on forces
    for (int i = 0; i < n_particles; i++)
    {
        v_x_initial[i] += force_x[i] * 0.01;
        v_y_initial[i] += force_y[i] * 0.01;
        v_z_initial[i] += force_z[i] * 0.01;
    }

    // Print final positions and velocities
    for (int i = 0; i < n_particles; i++)
    {
        printf("Particle %d: x = %.2f, y = %.2f, z = %.2f, v_x = %.2f, v_y = %.2f, v_z = %.2f\n", i, x_initial[i], y_initial[i], z_initial[i], v_x_initial[i], v_y_initial[i], v_z_initial[i]);
    }

    return 0;
}
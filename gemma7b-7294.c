//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n_particles = 1000;
    double mass = 1.0e-3; // kg
    double charge = 1.6e-19; // C

    // Allocate memory for particle positions and velocities
    double *x = (double *)malloc(n_particles * sizeof(double));
    double *y = (double *)malloc(n_particles * sizeof(double));
    double *z = (double *)malloc(n_particles * sizeof(double));
    double *vx = (double *)malloc(n_particles * sizeof(double));
    double *vy = (double *)malloc(n_particles * sizeof(double));
    double *vz = (double *)malloc(n_particles * sizeof(double));

    // Initialize particle positions and velocities
    for (int i = 0; i < n_particles; i++)
    {
        x[i] = y[i] = z[i] = 0.0;
        vx[i] = vy[i] = vz[i] = 0.0;
    }

    // Simulate particle motion
    for (int t = 0; t < 1000; t++)
    {
        // Calculate electric force on each particle
        for (int i = 0; i < n_particles; i++)
        {
            double f_x = 0.0;
            double f_y = 0.0;
            double f_z = 0.0;
            for (int j = 0; j < n_particles; j++)
            {
                if (i != j)
                {
                    double dx = x[i] - x[j];
                    double dy = y[i] - y[j];
                    double dz = z[i] - z[j];
                    double r = sqrt(dx * dx + dy * dy + dz * dz);
                    double f_mag = charge * charge / r;
                    f_x += f_mag * dx / r;
                    f_y += f_mag * dy / r;
                    f_z += f_mag * dz / r;
                }
            }

            vx[i] += f_x * 0.01;
            vy[i] += f_y * 0.01;
            vz[i] += f_z * 0.01;
        }

        // Update particle positions
        for (int i = 0; i < n_particles; i++)
        {
            x[i] += vx[i] * 0.01;
            y[i] += vy[i] * 0.01;
            z[i] += vz[i] * 0.01;
        }
    }

    // Free memory
    free(x);
    free(y);
    free(z);
    free(vx);
    free(vy);
    free(vz);

    return 0;
}
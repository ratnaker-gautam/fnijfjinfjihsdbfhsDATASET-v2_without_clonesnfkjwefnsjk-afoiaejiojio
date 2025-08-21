//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
    int N = 100; // Number of particles
    double dt = 0.01; // Time step
    double G = 6.67408e-11; // Gravitational constant

    srand(time(NULL));

    double x[N], y[N], vx[N], vy[N];
    double m[N];

    for (int i = 0; i < N; i++) {
        x[i] = (double)rand() / RAND_MAX; // Random x coordinate
        y[i] = (double)rand() / RAND_MAX; // Random y coordinate
        vx[i] = (double)rand() / RAND_MAX; // Random x velocity
        vy[i] = (double)rand() / RAND_MAX; // Random y velocity
        m[i] = 1; // Mass of each particle
    }

    double t = 0;
    while (t < 100) {
        for (int i = 0; i < N; i++) {
            double x_dot = vx[i] * dt; // Update x position
            double y_dot = vy[i] * dt; // Update y position
            double m_dot = m[i] * dt; // Update mass

            // Calculate gravitational force
            double force[2] = {0.0, 0.0};
            for (int j = 0; j < N; j++) {
                double dx = x[i] - x[j];
                double dy = y[i] - y[j];
                double r = sqrt(dx * dx + dy * dy);
                double dist = 0.0;
                if (r > 0) {
                    dist = 1 / pow(r, 3);
                }
                force[0] += dist * G * m[j] * dx / r;
                force[1] += dist * G * m[j] * dy / r;
            }

            // Update velocities and positions
            vx[i] += x_dot * dt + force[0] * dt / m_dot;
            vy[i] += y_dot * dt + force[1] * dt / m_dot;
            x[i] += x_dot * dt;
            y[i] += y_dot * dt;
        }

        t += dt;
    }

    return 0;
}
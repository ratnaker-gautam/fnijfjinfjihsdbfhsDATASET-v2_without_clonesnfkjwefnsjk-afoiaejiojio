//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000
#define G 6.674e-11
#define dt 0.01

double x[N], y[N], z[N];
double vx[N], vy[N], vz[N];
double ax[N], ay[N], az[N];
double m[N];

void init()
{
    for (int i = 0; i < N; i++)
    {
        x[i] = rand() % 20 - 10;
        y[i] = rand() % 20 - 10;
        z[i] = rand() % 20 - 10;
        vx[i] = rand() % 5 - 2.5;
        vy[i] = rand() % 5 - 2.5;
        vz[i] = rand() % 5 - 2.5;
        m[i] = rand() % 10 + 1;
    }
}

void calculate_acceleration()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            double dx = x[j] - x[i];
            double dy = y[j] - y[i];
            double dz = z[j] - z[i];
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            if (r > 0)
            {
                double force_magnitude = G * m[i] * m[j] / pow(r, 2);
                double force_x = force_magnitude * dx / r;
                double force_y = force_magnitude * dy / r;
                double force_z = force_magnitude * dz / r;

                ax[i] += force_x;
                ay[i] += force_y;
                az[i] += force_z;
            }
        }
    }
}

void update_velocity()
{
    for (int i = 0; i < N; i++)
    {
        vx[i] += ax[i] * dt;
        vy[i] += ay[i] * dt;
        vz[i] += az[i] * dt;
    }
}

void update_position()
{
    for (int i = 0; i < N; i++)
    {
        x[i] += vx[i] * dt;
        y[i] += vy[i] * dt;
        z[i] += vz[i] * dt;
    }
}

void print_system_state()
{
    for (int i = 0; i < N; i++)
    {
        printf("Object %d: Position - (%f, %f, %f), Velocity - (%f, %f, %f)\n", i + 1, x[i], y[i], z[i], vx[i], vy[i], vz[i]);
    }
}

int main()
{
    srand(time(NULL));
    init();

    int iterations = 100;

    for (int i = 0; i < iterations; i++)
    {
        calculate_acceleration();
        update_velocity();
        update_position();

        printf("Iteration %d:\n", i + 1);
        print_system_state();
    }

    return 0;
}
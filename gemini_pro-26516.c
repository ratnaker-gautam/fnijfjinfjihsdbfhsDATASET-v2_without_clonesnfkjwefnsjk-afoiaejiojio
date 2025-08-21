//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

typedef struct
{
    double x, y, z;
} vector;

typedef struct
{
    double mass;
    vector position;
    vector velocity;
} body;

const double G = 6.674e-11;

void init_simulation(body *bodies, int count)
{
    srand(time(NULL));
    for (int i = 0; i < count; i++)
    {
        bodies[i].mass = rand() % 1000 + 1;
        bodies[i].position.x = rand() % 100000;
        bodies[i].position.y = rand() % 100000;
        bodies[i].position.z = rand() % 100000;
        bodies[i].velocity.x = rand() % 100;
        bodies[i].velocity.y = rand() % 100;
        bodies[i].velocity.z = rand() % 100;
    }
}

void update_simulation(body *bodies, int count, double dt)
{
    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            vector r = {bodies[j].position.x - bodies[i].position.x,
                         bodies[j].position.y - bodies[i].position.y,
                         bodies[j].position.z - bodies[i].position.z};
            double r_mag = sqrt(pow(r.x, 2) + pow(r.y, 2) + pow(r.z, 2));
            double force = G * bodies[i].mass * bodies[j].mass / pow(r_mag, 3);
            vector f = {force * r.x / r_mag, force * r.y / r_mag, force * r.z / r_mag};
            bodies[i].velocity.x += f.x * dt / bodies[i].mass;
            bodies[i].velocity.y += f.y * dt / bodies[i].mass;
            bodies[i].velocity.z += f.z * dt / bodies[i].mass;
            bodies[j].velocity.x -= f.x * dt / bodies[j].mass;
            bodies[j].velocity.y -= f.y * dt / bodies[j].mass;
            bodies[j].velocity.z -= f.z * dt / bodies[j].mass;
        }
        bodies[i].position.x += bodies[i].velocity.x * dt;
        bodies[i].position.y += bodies[i].velocity.y * dt;
        bodies[i].position.z += bodies[i].velocity.z * dt;
    }
}

void draw_simulation(body *bodies, int count)
{
    for (int i = 0; i < count; i++)
    {
        printf("Body %d: (%.2f, %.2f, %.2f)\n", i, bodies[i].position.x, bodies[i].position.y, bodies[i].position.z);
    }
}

int main()
{
    const int count = 10;
    body bodies[count];
    init_simulation(bodies, count);
    double dt = 0.001;
    for (int i = 0; i < 10000; i++)
    {
        update_simulation(bodies, count, dt);
    }
    draw_simulation(bodies, count);
    return 0;
}
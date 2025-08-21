//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct
{
    double mass;
    double charge;
    double position[3];
    double velocity[3];
    double acceleration[3];
} particle;

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of particles
    particle particles[100];

    // Initialize the particles
    for (int i = 0; i < 100; i++)
    {
        particles[i].mass = 1.0;
        particles[i].charge = 1.0;

        // Generate a random position for the particle
        particles[i].position[0] = (double)(rand() % 100) / 100.0;
        particles[i].position[1] = (double)(rand() % 100) / 100.0;
        particles[i].position[2] = (double)(rand() % 100) / 100.0;

        // Generate a random velocity for the particle
        particles[i].velocity[0] = (double)(rand() % 100) / 100.0;
        particles[i].velocity[1] = (double)(rand() % 100) / 100.0;
        particles[i].velocity[2] = (double)(rand() % 100) / 100.0;

        // Set the acceleration of the particle to zero
        particles[i].acceleration[0] = 0.0;
        particles[i].acceleration[1] = 0.0;
        particles[i].acceleration[2] = 0.0;
    }

    // Update the positions and velocities of the particles
    for (int t = 0; t < 1000; t++)
    {
        // Calculate the force on each particle
        for (int i = 0; i < 100; i++)
        {
            for (int j = i + 1; j < 100; j++)
            {
                // Calculate the distance between the two particles
                double dx = particles[i].position[0] - particles[j].position[0];
                double dy = particles[i].position[1] - particles[j].position[1];
                double dz = particles[i].position[2] - particles[j].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the force between the two particles
                double force = particles[i].charge * particles[j].charge / (distance * distance);

                // Calculate the acceleration on particle i due to particle j
                particles[i].acceleration[0] += force * dx / distance;
                particles[i].acceleration[1] += force * dy / distance;
                particles[i].acceleration[2] += force * dz / distance;
            }
        }

        // Update the velocities of the particles
        for (int i = 0; i < 100; i++)
        {
            particles[i].velocity[0] += particles[i].acceleration[0] * 0.01;
            particles[i].velocity[1] += particles[i].acceleration[1] * 0.01;
            particles[i].velocity[2] += particles[i].acceleration[2] * 0.01;
        }

        // Update the positions of the particles
        for (int i = 0; i < 100; i++)
        {
            particles[i].position[0] += particles[i].velocity[0] * 0.01;
            particles[i].position[1] += particles[i].velocity[1] * 0.01;
            particles[i].position[2] += particles[i].velocity[2] * 0.01;
        }
    }

    // Print the positions of the particles
    for (int i = 0; i < 100; i++)
    {
        printf("(%f, %f, %f)\n", particles[i].position[0], particles[i].position[1], particles[i].position[2]);
    }

    return 0;
}
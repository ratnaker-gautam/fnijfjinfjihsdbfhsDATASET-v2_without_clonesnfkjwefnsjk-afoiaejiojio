//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
    srand(time(0)); // Seed random number generator with current time for randomness
    int num = 100; // Number of particles in simulation
    int dim = 3; // Dimension of simulation (3D)
    float mass = 1.0; // Mass of each particle
    float dt = 0.1; // Time step for simulation
    float total_force = 0.0;
    float total_velocity[3]; // Vector to store total velocity of particles
    float total_momentum[3]; // Vector to store total momentum of particles
    float total_energy = 0.0;
    float time = 0.0;

    // Create particles
    float x[num], y[num], z[num];
    float vx[num], vy[num], vz[num];
    float mx[num], my[num], mz[num];

    for (int i = 0; i < num; i++) {
        x[i] = (rand() / (RAND_MAX + 1.0)) * 100 - 50; // Random x-coordinate
        y[i] = (rand() / (RAND_MAX + 1.0)) * 100 - 50; // Random y-coordinate
        z[i] = (rand() / (RAND_MAX + 1.0)) * 100 - 50; // Random z-coordinate
        vx[i] = (rand() / (RAND_MAX + 1.0)) * 2.0 - 1.0; // Random x-velocity
        vy[i] = (rand() / (RAND_MAX + 1.0)) * 2.0 - 1.0; // Random y-velocity
        vz[i] = (rand() / (RAND_MAX + 1.0)) * 2.0 - 1.0; // Random z-velocity
        mx[i] = mass; // Mass of each particle
        my[i] = mass; // Mass of each particle
        mz[i] = mass; // Mass of each particle
    }

    // Initialize total velocity and momentum vectors
    for (int i = 0; i < dim; i++) {
        total_velocity[i] = 0.0; // Initialize total velocity to zero
        total_momentum[i] = 0.0; // Initialize total momentum to zero
    }

    // Simulation loop
    while (time < 1000) {
        for (int i = 0; i < num; i++) {
            // Calculate forces
            float force[3] = {0.0, 0.0, 0.0};
            for (int j = 0; j < num; j++) {
                float dx = x[i] - x[j];
                float dy = y[i] - y[j];
                float dz = z[i] - z[j];
                float dist = sqrt(dx * dx + dy * dy + dz * dz);
                float r = (dist <= 10.0)? 1.0 : (dist - 10.0) / (10.0 - dist); // Calculate inverse square distance
                force[0] += -6.0 * mx[j] * r * (x[i] - x[j]); // Calculate x-component of force
                force[1] += -6.0 * my[j] * r * (y[i] - y[j]); // Calculate y-component of force
                force[2] += -6.0 * mz[j] * r * (z[i] - z[j]); // Calculate z-component of force
            }

            // Update velocities and positions
            vx[i] += dt * (force[0] / mx[i]);
            vy[i] += dt * (force[1] / my[i]);
            vz[i] += dt * (force[2] / mz[i]);
            x[i] += dt * vx[i];
            y[i] += dt * vy[i];
            z[i] += dt * vz[i];

            // Update total velocity and momentum vectors
            total_velocity[0] += vx[i] / num;
            total_velocity[1] += vy[i] / num;
            total_velocity[2] += vz[i] / num;
            total_momentum[0] += mx[i] * vx[i];
            total_momentum[1] += my[i] * vy[i];
            total_momentum[2] += mz[i] * vz[i];
        }

        // Update total energy
        for (int i = 0; i < dim; i++) {
            total_energy += 0.5 * mass * (total_velocity[i] * total_velocity[i] + total_momentum[i] * total_momentum[i]);
        }

        // Update time
        time += dt;
    }

    // Print results
    printf("Total velocity: (%f, %f, %f)\n", total_velocity[0], total_velocity[1], total_velocity[2]);
    printf("Total momentum: (%f, %f, %f)\n", total_momentum[0], total_momentum[1], total_momentum[2]);
    printf("Total energy: %f\n", total_energy);

    return 0;
}
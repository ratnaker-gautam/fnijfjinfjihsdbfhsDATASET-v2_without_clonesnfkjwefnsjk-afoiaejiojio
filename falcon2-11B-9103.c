//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: unmistakable
#include <stdio.h>
#include <math.h>

int main()
{
    // Solar System Constants
    double pi = 3.14159265359;
    double earth_radius = 6371;
    double earth_mass = 5.972e24;
    double sun_radius = 696342;
    double sun_mass = 1.989e30;
    double gravity_constant = 6.674e-11;
    double acceleration = 9.80665;

    // Earth's Orbit Parameters
    double earth_orbital_radius = 149597871;
    double earth_orbital_velocity = 2 * pi * earth_orbital_radius / 86400;
    double earth_orbital_period = 1 / earth_orbital_velocity;

    // Sun's Orbit Parameters
    double sun_orbital_radius = 149597871;
    double sun_orbital_velocity = 2 * pi * sun_orbital_radius / 86400;
    double sun_orbital_period = 1 / sun_orbital_velocity;

    // Solar System Simulation
    double earth_position[3] = {0, 0, 0};
    double sun_position[3] = {0, 0, 0};
    double earth_velocity[3] = {0, 0, 0};
    double sun_velocity[3] = {0, 0, 0};
    double time = 0;

    while (time <= 86400) {
        // Update Earth's Position and Velocity
        earth_position[0] += earth_orbital_velocity * cos(earth_orbital_radius * time);
        earth_position[1] += earth_orbital_velocity * sin(earth_orbital_radius * time);
        earth_velocity[0] -= earth_orbital_velocity * sin(earth_orbital_radius * time);
        earth_velocity[1] += earth_orbital_velocity * cos(earth_orbital_radius * time);

        // Update Sun's Position and Velocity
        sun_position[0] += sun_orbital_velocity * cos(sun_orbital_radius * time);
        sun_position[1] += sun_orbital_velocity * sin(sun_orbital_radius * time);
        sun_velocity[0] -= sun_orbital_velocity * sin(sun_orbital_radius * time);
        sun_velocity[1] += sun_orbital_velocity * cos(sun_orbital_radius * time);

        // Calculate Gravitational Forces
        double earth_acceleration[3] = {0, 0, 0};
        double sun_acceleration[3] = {0, 0, 0};
        for (int i = 0; i < 3; i++) {
            earth_acceleration[i] = earth_mass * gravity_constant * sun_position[i] / pow(earth_orbital_radius, 3);
            sun_acceleration[i] = sun_mass * gravity_constant * earth_position[i] / pow(sun_orbital_radius, 3);
        }

        // Update Velocities with Accelerations
        earth_velocity[0] += earth_acceleration[0] / acceleration;
        earth_velocity[1] += earth_acceleration[1] / acceleration;
        earth_velocity[2] += earth_acceleration[2] / acceleration;
        sun_velocity[0] += sun_acceleration[0] / acceleration;
        sun_velocity[1] += sun_acceleration[1] / acceleration;
        sun_velocity[2] += sun_acceleration[2] / acceleration;

        // Update Time
        time += earth_orbital_period;
    }

    // Print Final Positions and Velocities
    printf("Earth's Final Position:\n");
    printf("x: %f\n", earth_position[0]);
    printf("y: %f\n", earth_position[1]);
    printf("z: %f\n\n", earth_position[2]);

    printf("Sun's Final Position:\n");
    printf("x: %f\n", sun_position[0]);
    printf("y: %f\n", sun_position[1]);
    printf("z: %f\n\n", sun_position[2]);

    printf("Earth's Final Velocity:\n");
    printf("x: %f\n", earth_velocity[0]);
    printf("y: %f\n", earth_velocity[1]);
    printf("z: %f\n\n", earth_velocity[2]);

    printf("Sun's Final Velocity:\n");
    printf("x: %f\n", sun_velocity[0]);
    printf("y: %f\n", sun_velocity[1]);
    printf("z: %f\n\n", sun_velocity[2]);

    return 0;
}
//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: mathematical
#include <stdio.h>
#include <math.h>

void simulate_solar_system(void) {
    double earth_radius = 6371; // in km
    double sun_radius = 695500; // in km
    double earth_mass = 5.97 * pow(10,24); // in kg
    double sun_mass = 1.989 * pow(10,30); // in kg
    double moon_mass = 7.34 * pow(10,22); // in kg
    double distance_sun_earth = 149.6 * pow(10,6); // in km
    double distance_moon_earth = 384400; // in km
    double time_step = 3600; // in seconds

    // Initialize positions and velocities of planets
    double earth_pos_x = 0;
    double earth_pos_y = 0;
    double earth_pos_z = distance_sun_earth;
    double earth_vel_x = 0;
    double earth_vel_y = 0;
    double earth_vel_z = 0;

    double moon_pos_x = 0;
    double moon_pos_y = 0;
    double moon_pos_z = distance_moon_earth;
    double moon_vel_x = 0;
    double moon_vel_y = 0;
    double moon_vel_z = 0;

    double sun_pos_x = 0;
    double sun_pos_y = 0;
    double sun_pos_z = 0;
    double sun_vel_x = 0;
    double sun_vel_y = 0;
    double sun_vel_z = 0;

    // Simulation loop
    for (int i = 0; i < 10000; i++) {
        // Calculate forces acting on planets
        double sun_force_x = (sun_mass / pow(distance_sun_earth, 2)) * (-earth_pos_x);
        double sun_force_y = (sun_mass / pow(distance_sun_earth, 2)) * (-earth_pos_y);
        double sun_force_z = (sun_mass / pow(distance_sun_earth, 2)) * (-earth_pos_z);

        double moon_force_x = (moon_mass / pow(distance_moon_earth, 2)) * (-moon_pos_x);
        double moon_force_y = (moon_mass / pow(distance_moon_earth, 2)) * (-moon_pos_y);
        double moon_force_z = (moon_mass / pow(distance_moon_earth, 2)) * (-moon_pos_z);

        // Update positions and velocities of planets
        earth_pos_x += earth_vel_x * time_step;
        earth_pos_y += earth_vel_y * time_step;
        earth_pos_z += earth_vel_z * time_step;

        earth_vel_x += (sun_force_x - moon_force_x) / earth_mass * time_step;
        earth_vel_y += (sun_force_y - moon_force_y) / earth_mass * time_step;
        earth_vel_z += (sun_force_z - moon_force_z) / earth_mass * time_step;

        moon_pos_x += moon_vel_x * time_step;
        moon_pos_y += moon_vel_y * time_step;
        moon_pos_z += moon_vel_z * time_step;

        moon_vel_x += (sun_force_x - moon_force_x) / moon_mass * time_step;
        moon_vel_y += (sun_force_y - moon_force_y) / moon_mass * time_step;
        moon_vel_z += (sun_force_z - moon_force_z) / moon_mass * time_step;

        // Print positions and velocities of planets
        printf("Earth position: (%f, %f, %f)\n", earth_pos_x, earth_pos_y, earth_pos_z);
        printf("Earth velocity: (%f, %f, %f)\n", earth_vel_x, earth_vel_y, earth_vel_z);
        printf("Moon position: (%f, %f, %f)\n", moon_pos_x, moon_pos_y, moon_pos_z);
        printf("Moon velocity: (%f, %f, %f)\n", moon_vel_x, moon_vel_y, moon_vel_z);
        printf("Sun position: (%f, %f, %f)\n", sun_pos_x, sun_pos_y, sun_pos_z);
        printf("Sun velocity: (%f, %f, %f)\n", sun_vel_x, sun_vel_y, sun_vel_z);
    }
}

int main() {
    simulate_solar_system();
    return 0;
}
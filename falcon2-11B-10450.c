//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: distributed
#include <stdio.h>
#include <math.h>

double planet1_mass = 1.0;
double planet2_mass = 2.0;
double planet1_radius = 1.0;
double planet2_radius = 1.0;
double planet1_position_x = 0.0;
double planet1_position_y = 0.0;
double planet2_position_x = 0.0;
double planet2_position_y = 0.0;
double planet1_velocity_x = 0.0;
double planet1_velocity_y = 0.0;
double planet2_velocity_x = 0.0;
double planet2_velocity_y = 0.0;

double distance_between_planets(double x1, double y1, double x2, double y2) {
    return sqrt(pow((x1 - x2), 2) + pow((y1 - y2), 2));
}

void update_planet_positions(double dt, double acceleration) {
    planet1_position_x += planet1_velocity_x * dt;
    planet1_position_y += planet1_velocity_y * dt;
    planet2_position_x += planet2_velocity_x * dt;
    planet2_position_y += planet2_velocity_y * dt;
}

void update_planet_velocities(double dt, double acceleration) {
    planet1_velocity_x += planet1_velocity_x * dt * acceleration;
    planet1_velocity_y += planet1_velocity_y * dt * acceleration;
    planet2_velocity_x += planet2_velocity_x * dt * acceleration;
    planet2_velocity_y += planet2_velocity_y * dt * acceleration;
}

double gravitational_force(double distance, double mass1, double mass2) {
    return -6.67430e-11 * pow(distance, -2) * mass1 * mass2;
}

void simulate_gravity(double dt, double acceleration) {
    double distance = distance_between_planets(planet1_position_x, planet1_position_y, planet2_position_x, planet2_position_y);
    double force = gravitational_force(distance, planet1_mass, planet2_mass);
    double magnitude = sqrt(pow(planet1_velocity_x, 2) + pow(planet1_velocity_y, 2));
    planet1_velocity_x += force / magnitude * planet1_velocity_x;
    planet1_velocity_y += force / magnitude * planet1_velocity_y;
    update_planet_velocities(dt, acceleration);
}

int main() {
    double dt = 0.01;
    double acceleration = 1.0;

    while (1) {
        printf("Planet 1 Position: (%f, %f)\n", planet1_position_x, planet1_position_y);
        printf("Planet 2 Position: (%f, %f)\n", planet2_position_x, planet2_position_y);
        printf("Planet 1 Velocity: (%f, %f)\n", planet1_velocity_x, planet1_velocity_y);
        printf("Planet 2 Velocity: (%f, %f)\n", planet2_velocity_x, planet2_velocity_y);
        printf("\n");

        simulate_gravity(dt, acceleration);
        update_planet_positions(dt, acceleration);
    }

    return 0;
}
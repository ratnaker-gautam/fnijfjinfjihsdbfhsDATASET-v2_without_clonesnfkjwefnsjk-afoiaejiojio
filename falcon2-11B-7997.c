//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <math.h>
#define PI 3.14159265358979323846

struct planet {
    double mass;
    double radius;
    double x;
    double y;
};

void simulate_gravity(struct planet* planets, int num_planets) {
    double dt = 0.001; // simulation time step
    double force[num_planets][num_planets];
    double acceleration[num_planets][num_planets];
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            force[i][j] = 0;
        }
    }
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double r = sqrt(dx * dx + dy * dy);
            double rho = planets[i].mass / (4 * PI * planets[i].radius * planets[i].radius);
            double g = 6.67430 * pow(10, -11); // gravitational constant in m^3/kg/s^2
            double f = -g * planets[i].mass * planets[j].mass / rho * (dx / r + dy / r);
            force[i][j] = f;
            acceleration[i][j] = f / planets[i].mass;
        }
    }
    for (int i = 0; i < num_planets; i++) {
        double old_x = planets[i].x;
        double old_y = planets[i].y;
        for (int j = 0; j < num_planets; j++) {
            planets[i].x += dt * acceleration[i][j];
            planets[i].y += dt * acceleration[i][j];
        }
        double new_x = planets[i].x;
        double new_y = planets[i].y;
        if (fabs(new_x - old_x) < 1e-6 && fabs(new_y - old_y) < 1e-6) {
            break;
        }
    }
    printf("Simulation completed in %f seconds\n", (double) num_planets * num_planets * dt);
}

int main() {
    struct planet earth = {1.989e30, 6.371e6, 0, 0};
    struct planet moon = {7.342e22, 1.737e6, 3.844e6, 0};
    struct planet mars = {6.39e23, 3.395e6, 1.5e7, 0};
    simulate_gravity(&earth, 1);
    simulate_gravity(&earth, 2);
    simulate_gravity(&earth, 3);
    return 0;
}
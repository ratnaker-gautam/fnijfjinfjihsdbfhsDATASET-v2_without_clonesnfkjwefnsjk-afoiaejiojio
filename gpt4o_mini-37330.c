//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define DT 0.01 // Time step (seconds)
#define L 1.0 // Length of pendulum (meters)
#define MAX_TIME 10.0 // Simulation time in seconds

typedef struct {
    double angle; // Angle in radians
    double angular_velocity; // Angular velocity in radians/s
} Pendulum;

void update(Pendulum* p, double dt) {
    double angular_acceleration = -(G / L) * sin(p->angle);
    p->angular_velocity += angular_acceleration * dt;
    p->angle += p->angular_velocity * dt;

    // Simple damping
    p->angular_velocity *= 0.99;

    // Keep the angle within -pi to pi
    if (p->angle < -M_PI) p->angle += 2 * M_PI;
    if (p->angle > M_PI) p->angle -= 2 * M_PI;
}

void print_state(double time, Pendulum* p) {
    printf("Time: %.2f s  Angle: %.2f rad  Velocity: %.2f rad/s\n", time, p->angle, p->angular_velocity);
}

int main() {
    Pendulum pendulum = { M_PI / 4, 0.0 }; // Initial angle (45 degrees), initial velocity (0)
    double time = 0.0;

    printf("Pendulum Simulation\n");
    printf("=================================\n");
    printf("Time (s)   Angle (rad)   Velocity (rad/s)\n");
    printf("=================================\n");

    while (time < MAX_TIME) {
        print_state(time, &pendulum);
        update(&pendulum, DT);
        time += DT;

        // Sleep to slow down the simulation for better visibility
        usleep(50000); // Sleep for 50 milliseconds
    }

    return 0;
}
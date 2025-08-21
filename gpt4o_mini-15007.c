//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define G 9.81  // acceleration due to gravity (m/s^2)
#define TIME_STEP 0.02  // time increment for each simulation step (in seconds)
#define TOTAL_TIME 10.0  // total time to run the simulation (in seconds)

typedef struct {
    double angle;  // current angle (in radians)
    double angular_velocity;  // current angular velocity (in radians/second)
    double length;  // length of the pendulum (in meters)
    double damping;  // damping factor
} Pendulum;

void initialize_pendulum(Pendulum* p, double length, double initial_angle, double damping) {
    p->length = length;
    p->angle = initial_angle;
    p->angular_velocity = 0.0;
    p->damping = damping;
}

void update_pendulum(Pendulum* p) {
    // Calculate angular acceleration
    double angular_acceleration = (-G / p->length) * sin(p->angle) - p->damping * p->angular_velocity;

    // Update the angle and angular velocity using Euler's method
    p->angular_velocity += angular_acceleration * TIME_STEP;
    p->angle += p->angular_velocity * TIME_STEP;
}

void print_pendulum_state(double time, Pendulum* p) {
    printf("Time: %.2f s | Angle: %.2f rad | Angular Velocity: %.2f rad/s\n", 
            time, p->angle, p->angular_velocity);
}

void simulate_pendulum(double length, double initial_angle, double damping) {
    Pendulum p;
    initialize_pendulum(&p, length, initial_angle, damping);

    for (double t = 0; t <= TOTAL_TIME; t += TIME_STEP) {
        update_pendulum(&p);
        print_pendulum_state(t, &p);
        usleep(200000);  // Sleep for 200 ms for visualization
    }
}

int main() {
    double length = 1.0;  // Length of the pendulum (in meters)
    double initial_angle = PI / 4;  // Initial angle (in radians)
    double damping = 0.05;  // Damping factor

    printf("Starting pendulum simulation...\n");
    printf("Length: %.2f m | Initial Angle: %.2f rad | Damping: %.2f\n", 
            length, initial_angle, damping);
    
    simulate_pendulum(length, initial_angle, damping);

    printf("Pendulum simulation completed.\n");
    return 0;
}
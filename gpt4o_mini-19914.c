//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: real-life
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define GRAVITY 9.81 // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.05 // Time step for simulation (seconds)
#define MAX_TIME 10 // Total simulation time (seconds)
#define PI 3.14159265358979323846

typedef struct {
    double angle;    // Angle (radians)
    double angular_velocity; // Angular velocity (rad/s)
    double length;   // Length of the pendulum (meters)
} Pendulum;

void initialize_pendulum(Pendulum *p, double length, double initial_angle) {
    p->length = length;
    p->angle = initial_angle * (PI / 180); // Convert degrees to radians
    p->angular_velocity = 0.0; // Start with no angular velocity
}

void update_pendulum(Pendulum *p) {
    // Calculate angular acceleration
    double angular_acceleration = (-GRAVITY / p->length) * sin(p->angle);
    
    // Update angular velocity and angle using Euler's method
    p->angular_velocity += angular_acceleration * TIME_STEP;
    p->angle += p->angular_velocity * TIME_STEP;
}

void print_state(double time, Pendulum *p) {
    double x = p->length * sin(p->angle); // x position
    double y = -p->length * cos(p->angle); // y position
    printf("Time: %.2f s | Angle: %.2f degrees | Position: (%.2f, %.2f)\n", 
            time, p->angle * (180 / PI), x, y); // Convert angle back to degrees
}

int main() {
    Pendulum p;
    double length = 2.0; // Length of the pendulum in meters
    double initial_angle = 45.0; // Initial angle in degrees

    initialize_pendulum(&p, length, initial_angle);

    printf("Pendulum Simulation\n");
    printf("Length: %.2f m | Initial Angle: %.2f degrees\n", length, initial_angle);

    for (double time = 0; time <= MAX_TIME; time += TIME_STEP) {
        print_state(time, &p);
        update_pendulum(&p);
        usleep(50000); // Sleep for 50 milliseconds for better output pacing
    }

    return 0;
}
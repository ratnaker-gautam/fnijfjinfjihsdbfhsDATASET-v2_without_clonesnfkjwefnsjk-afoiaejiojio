//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 9.81                    // Acceleration due to gravity (m/s^2)
#define PI 3.14159265358979323846
#define TIME_STEP 0.01          // Time step (seconds)
#define TOTAL_TIME 10.0         // Total simulation time (seconds)

// Function to calculate the new angle using the simple pendulum equations
double calculate_angle(double theta, double omega, double dt) {
    return theta + omega * dt;
}

// Function to calculate the new angular velocity
double calculate_angular_velocity(double omega, double theta, double dt) {
    double alpha = -(G / 1.0) * sin(theta); // Assuming length of pendulum = 1 meter
    return omega + alpha * dt;
}

// Function to print the pendulum state
void print_state(double time, double theta, double omega) {
    printf("Time: %.2f s, Angle: %.2f rad, Angular Velocity: %.2f rad/s\n", time, theta, omega);
}

// Main simulation function
void simulate_pendulum(double initial_angle, double initial_velocity) {
    double theta = initial_angle;        // Current angle (radians)
    double omega = initial_velocity;      // Current angular velocity (rad/s)
    
    for (double t = 0; t <= TOTAL_TIME; t += TIME_STEP) {
        // Print the current state of the pendulum
        print_state(t, theta, omega);
        
        // Update the angle and angular velocity for the next step
        theta = calculate_angle(theta, omega, TIME_STEP);
        omega = calculate_angular_velocity(omega, theta, TIME_STEP);
    }
}

int main() {
    // Initial conditions
    double initial_angle = PI / 4;        // Initial angle (45 degrees)
    double initial_velocity = 0.0;        // Initial angular velocity (0 rad/s)

    // Run the simulation
    simulate_pendulum(initial_angle, initial_velocity);
    
    return 0;
}
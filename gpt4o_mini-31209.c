//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // acceleration due to gravity in m/s^2
#define PI 3.141592653589793
#define TIME_STEP 0.1 // time step in seconds
#define TOTAL_TIME 10 // total time for the simulation in seconds

typedef struct {
    double angle;      // current angle of the pendulum in radians
    double angularVel; // current angular velocity in radians/second
    double length;     // length of the pendulum in meters
} Pendulum;

// Function to update the pendulum's angle and angular velocity
void updatePendulum(Pendulum *p, double dt) {
    // Calculate angular acceleration using the formula: a = -(g/l) * sin(theta)
    double angularAcc = -(G / p->length) * sin(p->angle);
    
    // Update angular velocity and angle
    p->angularVel += angularAcc * dt;
    p->angle += p->angularVel * dt;
}

// Function to print the current state of the pendulum
void printPendulumState(double time, Pendulum *p) {
    printf("Time: %.2f s, Angle: %.2f rad, Angular Velocity: %.2f rad/s\n", 
           time, p->angle, p->angularVel);
}

// Function to run the simulation
void runSimulation(Pendulum *p) {
    double time = 0.0;
    while (time <= TOTAL_TIME) {
        printPendulumState(time, p);
        updatePendulum(p, TIME_STEP);
        time += TIME_STEP;
        usleep(100000); // Sleep for 0.1 seconds to simulate real-time
    }
}

int main() {
    Pendulum pendulum;

    // Initialize pendulum properties
    pendulum.angle = PI / 4;         // Initial angle (45 degrees)
    pendulum.angularVel = 0.0;       // Initial angular velocity
    pendulum.length = 1.0;           // Length of the pendulum in meters

    printf("Pendulum Simulation\n");
    printf("====================\n");

    // Start the simulation
    runSimulation(&pendulum);

    return 0;
}
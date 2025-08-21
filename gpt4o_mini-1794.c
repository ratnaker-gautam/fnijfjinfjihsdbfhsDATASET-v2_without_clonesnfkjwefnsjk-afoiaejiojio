//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81         // Acceleration due to gravity (m/s^2)
#define LENGTH 1.0     // Length of the pendulum (m)
#define DAMPING 0.05   // Damping coefficient
#define TIME_STEP 0.01 // Time step for simulation (s)
#define TOTAL_TIME 10  // Total time for simulation (s)

typedef struct {
    double angle;     // Angle of the pendulum (radians)
    double angularVelocity; // Angular velocity (rad/s)
} Pendulum;

void initializePendulum(Pendulum *p, double initialAngle) {
    p->angle = initialAngle; // Initial angle in radians
    p->angularVelocity = 0; // Initial angular velocity
}

void updatePendulum(Pendulum *p, double timeStep) {
    // Calculate angular acceleration
    double angularAcceleration = (-G / LENGTH) * sin(p->angle) - DAMPING * p->angularVelocity;

    // Update angular velocity and angle
    p->angularVelocity += angularAcceleration * timeStep;
    p->angle += p->angularVelocity * timeStep;
}

void printPendulumState(double time, Pendulum *p) {
    // Convert angle from radians to degrees for output
    double angleDegrees = p->angle * (180.0 / M_PI);
    printf("Time: %.2f s, Angle: %.2f degrees, Angular Velocity: %.2f rad/s\n", time, angleDegrees, p->angularVelocity);
}

int main() {
    Pendulum pendulum;
    initializePendulum(&pendulum, 0.5); // Start with a 30-degree initial angle (0.5 radians)
    
    double time = 0.0;

    printf("Pendulum Simulation\n");
    printf("Initial Angle: %.2f degrees\n", pendulum.angle * (180.0 / M_PI));
    printf("--------------------------------------------------\n");

    // Start the simulation loop
    while (time <= TOTAL_TIME) {
        printPendulumState(time, &pendulum);
        updatePendulum(&pendulum, TIME_STEP);
        time += TIME_STEP;

        // Sleep for a short duration to simulate real-time updates
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define G 9.81          // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.01  // Time step for the simulation (s)
#define LENGTH 1.0      // Length of the pendulum (m)
#define MAX_TIME 10.0   // Maximum time to simulate (s)

typedef struct {
    double angle;       // Current angle (radians)
    double angularVelocity; // Current angular velocity (rad/s)
} Pendulum;

double calculatePotentialEnergy(Pendulum* pendulum) {
    return LENGTH * G * (1 - cos(pendulum->angle));
}

double calculateKineticEnergy(Pendulum* pendulum) {
    return 0.5 * pow(pendulum->angularVelocity, 2) * pow(LENGTH, 2);
}

void updatePendulum(Pendulum* pendulum) {
    // Simple harmonic motion equation for a pendulum
    double angularAcceleration = - (G / LENGTH) * sin(pendulum->angle);
    
    pendulum->angularVelocity += angularAcceleration * TIME_STEP;
    pendulum->angle += pendulum->angularVelocity * TIME_STEP;
}

void printState(double time, Pendulum* pendulum) {
    double potentialEnergy = calculatePotentialEnergy(pendulum);
    double kineticEnergy = calculateKineticEnergy(pendulum);
    double totalEnergy = potentialEnergy + kineticEnergy;

    printf("Time: %.2f s | Angle: %.2f rad | Angular Velocity: %.2f rad/s | ", 
           time, pendulum->angle, pendulum->angularVelocity);
    printf("Potential Energy: %.2f J | Kinetic Energy: %.2f J | Total Energy: %.2f J\n", 
           potentialEnergy, kineticEnergy, totalEnergy);
}

int main() {
    Pendulum pendulum;
    pendulum.angle = M_PI / 4;            // Initial angle (45 degrees)
    pendulum.angularVelocity = 0.0;       // Initial angular velocity

    printf("Pendulum Simulation:\n");
    printf("Initial State: Angle = %.2f rad, Angular Velocity = %.2f rad/s\n",
           pendulum.angle, pendulum.angularVelocity);
    printf("Time\t| Angle\t| Angular Velocity\t| Potential Energy\t| Kinetic Energy\t| Total Energy\n");
    printf("==============================================================================\n");

    for (double time = 0; time < MAX_TIME; time += TIME_STEP) {
        printState(time, &pendulum);
        updatePendulum(&pendulum);
        usleep(100000);  // Sleep for 100 ms to simulate real-time
    }

    return 0;
}
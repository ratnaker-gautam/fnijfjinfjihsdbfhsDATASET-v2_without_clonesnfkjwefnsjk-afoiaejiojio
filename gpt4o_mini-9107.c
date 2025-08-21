//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: interoperable
#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <stdlib.h>

#define PI 3.14159265
#define G 9.81 // acceleration due to gravity (m/s^2)
#define LENGTH 1.0 // length of the pendulum (m)
#define TIME_STEP 0.05 // time step for the simulation (seconds)
#define DAMPING 0.02 // damping factor

typedef struct {
    double angle; // current angle (radians)
    double angular_velocity; // current angular velocity (radians/s)
} Pendulum;

void update_pendulum(Pendulum *pendulum) {
    // Calculate the angular acceleration
    double angular_acceleration = (-G / LENGTH) * sin(pendulum->angle) - DAMPING * pendulum->angular_velocity;
    
    // Update the angular velocity and angle
    pendulum->angular_velocity += angular_acceleration * TIME_STEP;
    pendulum->angle += pendulum->angular_velocity * TIME_STEP;

    // Constrain the angle between -PI and PI
    if (pendulum->angle > PI) {
        pendulum->angle -= 2 * PI;
    } else if (pendulum->angle < -PI) {
        pendulum->angle += 2 * PI;
    }
}

void display_pendulum(Pendulum *pendulum) {
    // Clear the console
    printf("\033[H\033[J"); // ANSI escape codes to clear the console
    printf("Pendulum Simulation\n");
    printf("Angle: %.2f radians\n", pendulum->angle);
    
    // Display the pendulum
    int width = 40;
    int pendulum_pos = (int)(width / 2 + (pendulum->angle / PI) * (width / 4));
    
    for (int i = 0; i < width; i++) {
        if (i == pendulum_pos) {
            printf("O"); // pendulum bob
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    Pendulum pendulum;
    pendulum.angle = PI / 4; // initial angle (45 degrees)
    pendulum.angular_velocity = 0.0; // initial angular velocity
    
    while (1) {
        update_pendulum(&pendulum);
        display_pendulum(&pendulum);

        // Delay to simulate real-time motion
        usleep((useconds_t)(TIME_STEP * 1e6));
    }

    return 0;
}
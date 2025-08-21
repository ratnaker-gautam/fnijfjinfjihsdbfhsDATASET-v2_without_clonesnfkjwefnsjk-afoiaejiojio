//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Robot dimensions (in mm)
#define ROBOT_WIDTH 200
#define ROBOT_LENGTH 300

// Motor parameters (in mm/s)
#define MOTOR_SPEED 100
#define MOTOR_ACCELERATION 50

// Encoder precision (in mm)
#define ENCODER_PRECISION 0.1

// Trajectory parameters (in mm)
#define WAYPOINT_1_X 500
#define WAYPOINT_1_Y 1000
#define WAYPOINT_2_X 1000
#define WAYPOINT_2_Y 500

// Main function
int main() {
    // Initialize robot state
    double x = 0, y = 0, theta = 0;

    // Initialize motor state
    double v = 0, a = 0;

    // Set trajectory waypoints
    double waypoints[2][2] = {{WAYPOINT_1_X, WAYPOINT_1_Y}, {WAYPOINT_2_X, WAYPOINT_2_Y}};

    // Main control loop
    while (1) {
        // Calculate desired velocity and acceleration
        double dx = waypoints[0][0] - x;
        double dy = waypoints[0][1] - y;
        double dtheta = atan2(dy, dx) - theta;
        double v_desired = sqrt(dx * dx + dy * dy) / 5;
        double a_desired = (v_desired - v) / 5;

        // Limit velocity and acceleration
        if (v_desired > MOTOR_SPEED) {
            v_desired = MOTOR_SPEED;
        }
        if (a_desired > MOTOR_ACCELERATION) {
            a_desired = MOTOR_ACCELERATION;
        }

        // Update motor state
        v = v + a * ENCODER_PRECISION;
        a = a + a_desired * ENCODER_PRECISION;

        // Update robot state
        x = x + v * cos(theta) * ENCODER_PRECISION;
        y = y + v * sin(theta) * ENCODER_PRECISION;
        theta = theta + dtheta * ENCODER_PRECISION;

        // Check if trajectory completed
        if (fabs(dx) < ENCODER_PRECISION && fabs(dy) < ENCODER_PRECISION) {
            // Move to next waypoint
            waypoints[0][0] = waypoints[1][0];
            waypoints[0][1] = waypoints[1][1];
        }

        // Print robot state
        printf("x: %.2f mm, y: %.2f mm, theta: %.2f deg\n", x, y, theta * 180 / M_PI);
    }

    return 0;
}
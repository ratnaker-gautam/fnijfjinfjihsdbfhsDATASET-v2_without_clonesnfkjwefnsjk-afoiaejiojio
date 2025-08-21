//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Robot body and movement variables
int body[3]; // x, y, orientation
int speed[2]; // forward, rotation
int sensors[8]; // 0-7, clockwise

// Environment variables
int environment[10][10]; // 0-empty, 1-wall, 2-obstacle

// Movement functions
void forward() {
    body[0] += speed[0] * cos(body[2] * M_PI / 180);
    body[1] += speed[0] * sin(body[2] * M_PI / 180);
}

void backward() {
    forward();
}

void rotate_left() {
    body[2] -= speed[1];
}

void rotate_right() {
    body[2] += speed[1];
}

void stop() {
    speed[0] = 0;
    speed[1] = 0;
}

// Sensor functions
void read_sensors() {
    for (int i = 0; i < 8; i++) {
        // Calculate sensor angle and distance
        double angle = i * 45 * M_PI / 180;
        double distance = 0; // Placeholder for sensor distance calculation

        // Check for obstacles in the sensor's direction
        for (int j = 1; ; j++) {
            int x = body[0] + j * cos(angle);
            int y = body[1] + j * sin(angle);
            if (x < 0 || x >= 10 || y < 0 || y >= 10 || environment[x][y] != 0) {
                distance = j - 1;
                break;
            }
        }

        // Store the distance in the sensor array
        sensors[i] = distance;
    }
}

// Navigation functions
void avoid_obstacles() {
    // Check the front sensor
    if (sensors[0] < 10) {
        // Turn left or right to avoid the obstacle
        if (sensors[1] > sensors[7]) {
            rotate_left();
        } else {
            rotate_right();
        }
    } else {
        // Continue moving forward
        forward();
    }
}

void follow_wall() {
    // Check the right sensor
    if (sensors[2] < 10) {
        // Turn left to follow the wall
        rotate_left();
    } else {
        // Continue moving forward
        forward();
    }
}

// Main program
int main() {
    // Initialize the robot's state
    body[0] = 0;
    body[1] = 0;
    body[2] = 0;
    speed[0] = 1;
    speed[1] = 10;

    // Initialize the environment
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            environment[i][j] = 0;
        }
    }

    // Create a wall
    for (int i = 0; i < 10; i++) {
        environment[i][0] = 1;
    }

    // Create an obstacle
    environment[5][5] = 2;

    // Run the main loop
    while (1) {
        // Read the sensors
        read_sensors();

        // Avoid obstacles
        avoid_obstacles();

        // Follow the wall
        follow_wall();

        // Display the robot's position
        printf("Robot position: (%d, %d, %d)\n", body[0], body[1], body[2]);
    }

    return 0;
}
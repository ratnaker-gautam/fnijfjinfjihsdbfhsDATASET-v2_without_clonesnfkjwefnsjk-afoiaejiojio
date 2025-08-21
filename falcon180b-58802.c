//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to calculate angle between two points
double angle(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    return atan2(dy, dx);
}

// Function to move robot forward
void move_forward(double speed, double time) {
    printf("Moving forward at %.2f m/s for %.2f seconds...\n", speed, time);
}

// Function to turn robot left
void turn_left(double angle, double time) {
    printf("Turning left by %.2f degrees for %.2f seconds...\n", angle, time);
}

// Function to turn robot right
void turn_right(double angle, double time) {
    printf("Turning right by %.2f degrees for %.2f seconds...\n", angle, time);
}

// Function to stop robot
void stop_robot() {
    printf("Stopping robot...\n");
}

// Function to move robot in a square pattern
void square_pattern(double side_length, double speed, double turn_angle, int num_iterations) {
    double turn_time = (2 * turn_angle) / speed;
    for (int i = 0; i < num_iterations; i++) {
        move_forward(speed, side_length);
        turn_left(turn_angle, turn_time);
        move_forward(speed, side_length);
        turn_right(turn_angle, turn_time);
        move_forward(speed, side_length);
        turn_right(turn_angle, turn_time);
        move_forward(speed, side_length);
        turn_left(turn_angle, turn_time);
    }
}

// Function to move robot in a circle pattern
void circle_pattern(double radius, double speed, double turn_angle, int num_iterations) {
    double turn_time = (2 * turn_angle) / speed;
    double angle_increment = (2 * PI) / num_iterations;
    for (int i = 0; i < num_iterations; i++) {
        double angle = i * angle_increment;
        double x = cos(angle) * radius;
        double y = sin(angle) * radius;
        move_forward(speed, sqrt(pow(x, 2) + pow(y, 2)));
        turn_left(turn_angle, turn_time);
    }
}

int main() {
    srand(time(NULL));

    // Square pattern
    square_pattern(1.0, 0.5, 90.0, 4);

    // Circle pattern
    circle_pattern(1.0, 0.5, 90.0, 8);

    return 0;
}
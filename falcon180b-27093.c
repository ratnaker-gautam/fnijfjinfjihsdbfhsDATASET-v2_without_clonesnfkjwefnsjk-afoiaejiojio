//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define the robot's position and orientation
struct {
    double x;
    double y;
    double theta;
} robot;

// Define the robot's movement parameters
double speed = 0.5;
double turn_speed = 0.1;

// Define the robot's sensor readings
double sensor1 = 0.0;
double sensor2 = 0.0;

void initialize() {
    robot.x = 0.0;
    robot.y = 0.0;
    robot.theta = 0.0;
}

void move(double distance, double direction) {
    double radian = direction * PI / 180;
    double dx = distance * cos(radian);
    double dy = distance * sin(radian);

    robot.x += dx;
    robot.y += dy;
}

void turn(double angle) {
    robot.theta += angle;
}

void sense() {
    // Simulate sensor readings based on the robot's position and orientation
    sensor1 = sin(robot.theta) + cos(robot.theta / 2);
    sensor2 = cos(robot.theta) - sin(robot.theta / 2);
}

int main() {
    srand(time(NULL));
    initialize();

    // Move the robot in a random direction for a random distance
    int direction = rand() % 360;
    int distance = rand() % 100 + 1;
    move(distance, direction);

    // Turn the robot in a random direction for a random angle
    int turn_angle = rand() % 360;
    turn(turn_angle);

    // Sense the environment
    sense();

    // Print the robot's position, orientation, and sensor readings
    printf("Robot position: (%.2f, %.2f)\n", robot.x, robot.y);
    printf("Robot orientation: %.2f degrees\n", robot.theta);
    printf("Sensor 1 reading: %.2f\n", sensor1);
    printf("Sensor 2 reading: %.2f\n", sensor2);

    return 0;
}
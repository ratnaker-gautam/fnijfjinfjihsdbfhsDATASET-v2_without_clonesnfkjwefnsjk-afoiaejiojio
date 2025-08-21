//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the robot's position and orientation
typedef struct {
    double x;
    double y;
    double theta;
} Robot;

// Define the robot's movement functions
void move(Robot* robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

void turn(Robot* robot, double angle) {
    robot->theta += angle;
}

// Define the robot's sensor functions
double get_distance(Robot* robot, double target_x, double target_y) {
    double dx = target_x - robot->x;
    double dy = target_y - robot->y;
    return sqrt(dx*dx + dy*dy);
}

double get_angle(Robot* robot, double target_x, double target_y) {
    double dx = target_x - robot->x;
    double dy = target_y - robot->y;
    return atan2(dy, dx);
}

// Define the main program
int main() {
    // Initialize the robot's position and orientation
    Robot robot = {0.0, 0.0, 0.0};

    // Move the robot forward
    move(&robot, 10.0);

    // Turn the robot left
    turn(&robot, -PI/4);

    // Move the robot forward again
    move(&robot, 5.0);

    // Print the robot's current position and orientation
    printf("Position: (%.2f, %.2f)\n", robot.x, robot.y);
    printf("Orientation: %.2f radians\n", robot.theta);

    // Move the robot towards a target location
    double target_x = 10.0;
    double target_y = 8.0;
    double distance = get_distance(&robot, target_x, target_y);
    double angle = get_angle(&robot, target_x, target_y);
    printf("Distance to target: %.2f\n", distance);
    printf("Angle to target: %.2f radians\n", angle);

    // Turn the robot towards the target
    double turn_angle = angle - robot.theta;
    if (turn_angle > PI) {
        turn_angle -= 2*PI;
    } else if (turn_angle < -PI) {
        turn_angle += 2*PI;
    }
    turn(&robot, turn_angle);

    // Move the robot towards the target
    while (get_distance(&robot, target_x, target_y) > 0.1) {
        move(&robot, 0.1);
    }

    // Print the robot's final position and orientation
    printf("Final position: (%.2f, %.2f)\n", robot.x, robot.y);
    printf("Final orientation: %.2f radians\n", robot.theta);

    return 0;
}
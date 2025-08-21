//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.05
#define WHEEL_CIRCUMFERENCE (2 * PI * WHEEL_RADIUS)

typedef struct {
    double x;
    double y;
    double theta;
} Vector;

Vector robot;
double left_speed;
double right_speed;

void move(double distance) {
    double steps = distance / WHEEL_CIRCUMFERENCE;
    double turn_angle = (steps * robot.theta) / (2 * PI);
    double turn_distance = turn_angle * WHEEL_CIRCUMFERENCE;
    double straight_distance = distance - turn_distance;

    double left_steps = straight_distance / robot.theta;
    double right_steps = straight_distance / (2 * PI - robot.theta);

    left_speed = (left_steps * WHEEL_CIRCUMFERENCE) / steps;
    right_speed = (right_steps * WHEEL_CIRCUMFERENCE) / steps;
}

void turn(double angle) {
    double steps = angle / (2 * PI);
    double distance = steps * WHEEL_CIRCUMFERENCE;

    double left_steps = distance / robot.theta;
    double right_steps = distance / (2 * PI - robot.theta);

    left_speed = (left_steps * WHEEL_CIRCUMFERENCE) / steps;
    right_speed = (right_steps * WHEEL_CIRCUMFERENCE) / steps;
}

int main() {
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    printf("Enter the robot's initial position (x,y): ");
    scanf("%lf %lf", &robot.x, &robot.y);

    printf("Enter the robot's initial orientation (theta): ");
    scanf("%lf", &robot.theta);

    printf("Enter the distance to move (in meters): ");
    double distance = 0;
    scanf("%lf", &distance);

    move(distance);

    printf("Enter the angle to turn (in radians): ");
    double angle = 0;
    scanf("%lf", &angle);

    turn(angle);

    printf("The robot's final position is (%lf,%lf) with orientation %lf radians.\n", robot.x, robot.y, robot.theta);

    return 0;
}
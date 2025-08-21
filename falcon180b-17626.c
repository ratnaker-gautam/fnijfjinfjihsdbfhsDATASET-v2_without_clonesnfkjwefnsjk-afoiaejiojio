//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265359

typedef struct {
    double x;
    double y;
    double theta;
} Vector2D;

typedef struct {
    double x;
    double y;
    double z;
} Vector3D;

Vector2D forward(double distance, double theta) {
    Vector2D result;
    result.x = distance * cos(theta);
    result.y = distance * sin(theta);
    return result;
}

Vector2D turn(double angle, double theta) {
    Vector2D result;
    result.theta = theta + angle;
    if (result.theta > 2 * PI) {
        result.theta -= 2 * PI;
    } else if (result.theta < 0) {
        result.theta += 2 * PI;
    }
    return result;
}

Vector2D move(double distance, double theta) {
    Vector2D result;
    result.x = cos(theta) * distance;
    result.y = sin(theta) * distance;
    return result;
}

int main() {
    Vector2D robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    Vector2D target;
    target.x = 5;
    target.y = 5;

    Vector2D current_position;
    current_position.x = robot.x;
    current_position.y = robot.y;

    double distance = sqrt(pow(target.x - current_position.x, 2) + pow(target.y - current_position.y, 2));

    while (distance > 0.1) {
        Vector2D direction = turn(atan2(target.y - current_position.y, target.x - current_position.x) - robot.theta, 0.1);
        robot.theta = direction.theta;
        Vector2D movement = move(distance, robot.theta);
        robot.x += movement.x;
        robot.y += movement.y;
        current_position.x = robot.x;
        current_position.y = robot.y;
        distance = sqrt(pow(target.x - current_position.x, 2) + pow(target.y - current_position.y, 2));
    }

    printf("Robot reached target at (%lf, %lf)\n", robot.x, robot.y);

    return 0;
}
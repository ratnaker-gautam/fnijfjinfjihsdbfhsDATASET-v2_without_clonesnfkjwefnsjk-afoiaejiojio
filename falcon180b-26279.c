//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, theta;
} Vector;

Vector forward(Vector v, double d) {
    Vector result;
    result.x = v.x + d * cos(v.theta);
    result.y = v.y + d * sin(v.theta);
    result.theta = v.theta;
    return result;
}

Vector turn_left(Vector v, double angle) {
    Vector result;
    result.x = v.x;
    result.y = v.y;
    result.theta = v.theta - angle;
    if (result.theta < 0)
        result.theta += 2 * PI;
    return result;
}

Vector turn_right(Vector v, double angle) {
    Vector result;
    result.x = v.x;
    result.y = v.y;
    result.theta = v.theta + angle;
    if (result.theta > 2 * PI)
        result.theta -= 2 * PI;
    return result;
}

void move(Vector v, double d, double angle) {
    Vector new_v = forward(v, d);
    new_v = turn_left(new_v, angle);
    printf("Moved to (%f, %f)\n", new_v.x, new_v.y);
}

int main() {
    Vector robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    move(robot, 1, 90);
    move(robot, 2, -90);
    move(robot, 3, 180);

    return 0;
}
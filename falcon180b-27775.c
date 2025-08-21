//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, theta;
} Vector;

Vector forward(Vector v, double distance) {
    Vector result;
    result.x = v.x + distance * cos(v.theta);
    result.y = v.y + distance * sin(v.theta);
    result.theta = v.theta;
    return result;
}

Vector turn_left(Vector v, double angle) {
    Vector result;
    result.x = v.x;
    result.y = v.y;
    result.theta = v.theta - angle;
    if (result.theta < 0) {
        result.theta += 2 * PI;
    }
    return result;
}

Vector turn_right(Vector v, double angle) {
    Vector result;
    result.x = v.x;
    result.y = v.y;
    result.theta = v.theta + angle;
    if (result.theta >= 2 * PI) {
        result.theta -= 2 * PI;
    }
    return result;
}

int main() {
    srand(time(NULL));

    Vector robot = {0, 0, 0};
    Vector target = {10, 10, 0};

    int steps = 0;
    while (sqrt(pow(robot.x - target.x, 2) + pow(robot.y - target.y, 2)) > 0.1) {
        double dx = target.x - robot.x;
        double dy = target.y - robot.y;
        double angle = atan2(dy, dx);
        double distance = sqrt(pow(dx, 2) + pow(dy, 2));

        robot = forward(robot, distance / 2);
        robot = turn_left(robot, angle / 2);
        robot = forward(robot, distance / 2);

        steps++;
        if (steps > 1000) {
            printf("Failed to reach target!\n");
            return 1;
        }
    }

    printf("Reached target in %d steps.\n", steps);
    return 0;
}
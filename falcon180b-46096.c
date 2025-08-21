//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Point {
    double x;
    double y;
    double theta;
};

struct Vector {
    double vx;
    double vy;
};

double distance(struct Point a, struct Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double angle(struct Point a, struct Point b) {
    return atan2(b.y - a.y, b.x - a.x);
}

void move(struct Point robot, double speed, double turn) {
    struct Vector v = {speed * cos(robot.theta), speed * sin(robot.theta)};
    robot.x += v.vx;
    robot.y += v.vy;
    robot.theta += turn;
}

int main() {
    struct Point robot = {0, 0, 0};
    double speed = 1.0;
    double turn = 0.1;

    while (1) {
        printf("Current position: (%lf, %lf)\n", robot.x, robot.y);
        printf("Current heading: %lf radians\n", robot.theta);

        if (speed > 0) {
            move(robot, speed, turn);
        }

        if (speed == 0) {
            break;
        }
    }

    return 0;
}
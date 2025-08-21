//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} robot_t;

robot_t robot;

void move(double v, double w) {
    robot.x += v * cos(robot.theta) - w * sin(robot.theta);
    robot.y += v * sin(robot.theta) + w * cos(robot.theta);
}

void turn(double w) {
    robot.theta += w;
}

int main() {
    srand(time(NULL));
    robot.x = rand() % 100;
    robot.y = rand() % 100;
    robot.theta = rand() % 360;

    while (1) {
        printf("Current position: (%lf, %lf) facing %lf degrees\n", robot.x, robot.y, robot.theta);
        move(1, 0);
        turn(30);
        move(2, 0);
        turn(-60);
        move(3, 0);
        turn(90);
        move(4, 0);
        turn(-120);
        move(5, 0);
        turn(150);
        move(6, 0);
        turn(-180);
        move(7, 0);
        turn(210);
        move(8, 0);
        turn(-240);
        move(9, 0);
        turn(270);
        move(10, 0);
        turn(-300);
        move(11, 0);
        turn(330);
        move(12, 0);
        turn(-360);
    }
    return 0;
}
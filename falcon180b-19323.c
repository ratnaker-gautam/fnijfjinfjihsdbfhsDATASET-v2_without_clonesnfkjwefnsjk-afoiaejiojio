//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.05
#define WHEEL_BASE 0.2
#define MAX_SPEED 0.5
#define MAX_TURN 0.5

typedef struct {
    double x;
    double y;
    double theta;
} Robot;

Robot robot;

void move(double v, double w) {
    double delta_x = v * cos(robot.theta);
    double delta_y = v * sin(robot.theta);
    double delta_theta = w;

    robot.x += delta_x;
    robot.y += delta_y;
    robot.theta += delta_theta;
}

void turn(double w) {
    robot.theta += w;
}

void draw() {
    double front_x = robot.x + WHEEL_BASE / 2 * cos(robot.theta);
    double front_y = robot.y + WHEEL_BASE / 2 * sin(robot.theta);

    printf("%.2f %.2f\n", front_x, front_y);
}

int main() {
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    while (1) {
        printf("Enter command (f for forward, b for backward, l for left, r for right, s for stop, q to quit): ");
        char command = getchar();

        if (command == 'f') {
            move(MAX_SPEED, 0);
        } else if (command == 'b') {
            move(-MAX_SPEED, 0);
        } else if (command == 'l') {
            turn(MAX_TURN);
        } else if (command == 'r') {
            turn(-MAX_TURN);
        } else if (command =='s') {
            move(0, 0);
        } else if (command == 'q') {
            break;
        } else {
            printf("Invalid command\n");
        }

        draw();
    }

    return 0;
}
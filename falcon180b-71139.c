//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359
#define DISTANCE_THRESHOLD 50
#define TURN_THRESHOLD 10
#define SPEED 30

typedef struct {
    double x;
    double y;
    double theta;
} Robot;

void move(Robot *robot, double distance) {
    double dx = cos(robot->theta) * distance;
    double dy = sin(robot->theta) * distance;
    robot->x += dx;
    robot->y += dy;
}

void turn(Robot *robot, double theta) {
    robot->theta += theta;
}

int main() {
    Robot robot = {0, 0, 0};

    while (1) {
        printf("Enter command (f for forward, b for backward, l for left, r for right, s for stop): ");
        char command = getchar();

        if (command == 'f') {
            move(&robot, SPEED);
        } else if (command == 'b') {
            move(&robot, -SPEED);
        } else if (command == 'l') {
            turn(&robot, -TURN_THRESHOLD);
        } else if (command == 'r') {
            turn(&robot, TURN_THRESHOLD);
        } else if (command =='s') {
            break;
        } else {
            printf("Invalid command\n");
        }

        printf("Current position: (%lf, %lf, %lf)\n", robot.x, robot.y, robot.theta);
    }

    return 0;
}
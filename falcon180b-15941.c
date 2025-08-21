//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

struct Point {
    double x;
    double y;
};

struct Vector {
    double x;
    double y;
};

struct Robot {
    struct Point position;
    double heading;
    double speed;
};

void init_robot(struct Robot* robot, double x, double y, double heading) {
    robot->position.x = x;
    robot->position.y = y;
    robot->heading = heading;
    robot->speed = 0.0;
}

void move_robot(struct Robot* robot, double distance, double angle) {
    double dx = distance * cos(angle - robot->heading);
    double dy = distance * sin(angle - robot->heading);

    robot->position.x += dx;
    robot->position.y += dy;

    robot->heading = angle;
}

void turn_robot(struct Robot* robot, double angle) {
    robot->heading += angle;
}

void main() {
    srand(time(NULL));

    struct Robot robot;
    init_robot(&robot, 0.0, 0.0, 0.0);

    int num_commands = rand() % 10 + 1;

    for (int i = 0; i < num_commands; i++) {
        int command_type = rand() % 3;

        switch (command_type) {
            case 0:
                // Move command
                double distance = rand() % 100 + 1;
                double angle = rand() % 360;
                move_robot(&robot, distance, angle);
                printf("Move %.2f units at %.2f degrees.\n", distance, angle);
                break;

            case 1:
                // Turn command
                double turn_angle = rand() % 360;
                turn_robot(&robot, turn_angle);
                printf("Turn %.2f degrees.\n", turn_angle);
                break;

            case 2:
                // Stop command
                printf("Stop.\n");
                break;

            default:
                printf("Invalid command.\n");
        }
    }
}
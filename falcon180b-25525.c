//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

struct Vector3D {
    double x;
    double y;
    double z;
};

struct Robot {
    struct Vector3D position;
    struct Vector3D orientation;
    double speed;
    double turnSpeed;
};

void initializeRobot(struct Robot* robot) {
    robot->position.x = 0.0;
    robot->position.y = 0.0;
    robot->position.z = 0.0;
    robot->orientation.x = 0.0;
    robot->orientation.y = 0.0;
    robot->orientation.z = 0.0;
    robot->speed = 0.1;
    robot->turnSpeed = 0.01;
}

void moveForward(struct Robot* robot) {
    robot->position.x += robot->speed * cos(robot->orientation.z) * cos(robot->orientation.y);
    robot->position.y += robot->speed * sin(robot->orientation.z) * cos(robot->orientation.y);
    robot->position.z += robot->speed * sin(robot->orientation.y);
}

void turnLeft(struct Robot* robot) {
    robot->orientation.z += robot->turnSpeed;
}

void turnRight(struct Robot* robot) {
    robot->orientation.z -= robot->turnSpeed;
}

void main() {
    srand(time(NULL));

    struct Robot robot;
    initializeRobot(&robot);

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Move forward\n");
        printf("2. Turn left\n");
        printf("3. Turn right\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                moveForward(&robot);
                break;
            case 2:
                turnLeft(&robot);
                break;
            case 3:
                turnRight(&robot);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

        printf("Current position: (%lf, %lf, %lf)\n", robot.position.x, robot.position.y, robot.position.z);
        printf("Current orientation: (%lf, %lf, %lf)\n", robot.orientation.x, robot.orientation.y, robot.orientation.z);

    } while(choice!= 4);

    return 0;
}
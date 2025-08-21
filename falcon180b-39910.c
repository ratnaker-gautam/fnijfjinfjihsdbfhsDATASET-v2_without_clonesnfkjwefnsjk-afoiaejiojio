//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_ROBOT_NAME_LENGTH 20
#define MAX_ROBOT_SPEED 100

typedef struct {
    char name[MAX_ROBOT_NAME_LENGTH];
    int speed;
} Robot;

void initializeRobot(Robot* robot, const char* name) {
    strncpy(robot->name, name, MAX_ROBOT_NAME_LENGTH);
    robot->speed = 0;
}

void setRobotSpeed(Robot* robot, int speed) {
    robot->speed = speed;
}

int getRobotSpeed(Robot* robot) {
    return robot->speed;
}

void moveRobot(Robot* robot, int distance) {
    printf("Robot %s is moving %d units.\n", robot->name, distance);
}

int main() {
    Robot romeo;
    initializeRobot(&romeo, "Romeo");
    Robot juliet;
    initializeRobot(&juliet, "Juliet");

    printf("Romeo and Juliet meet.\n");
    moveRobot(&romeo, 10);
    moveRobot(&juliet, 20);

    printf("\nRomeo and Juliet fall in love.\n");
    setRobotSpeed(&romeo, MAX_ROBOT_SPEED);
    setRobotSpeed(&juliet, MAX_ROBOT_SPEED);
    moveRobot(&romeo, 30);
    moveRobot(&juliet, 40);

    printf("\nThe Capulets and Montagues fight.\n");
    setRobotSpeed(&romeo, 0);
    setRobotSpeed(&juliet, 0);
    moveRobot(&romeo, 0);
    moveRobot(&juliet, 0);

    printf("\nRomeo and Juliet decide to elope.\n");
    setRobotSpeed(&romeo, MAX_ROBOT_SPEED);
    setRobotSpeed(&juliet, MAX_ROBOT_SPEED);
    moveRobot(&romeo, 50);
    moveRobot(&juliet, 50);

    return 0;
}
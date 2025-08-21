//MISTRAL-7B DATASET v1.0 Category: Robot movement control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define LEFT_ANGLE 45
#define RIGHT_ANGLE 45
#define FORWARD_DISTANCE 10
#define BACKWARD_DISTANCE 10

typedef struct {
    float x;
    float y;
    float angle;
} position;

void forwardMove(position *position) {
    position->y += FORWARD_DISTANCE;
}

void backwardMove(position *position) {
    position->y -= BACKWARD_DISTANCE;
}

void leftTurn(position *position, float angle) {
    position->angle -= angle;
}

void rightTurn(position *position, float angle) {
    position->angle += angle;
}

void printPosition(position position) {
    printf("Position: (%f, %f), Angle: %f\n", position.x, position.y, position.angle);
}

int main() {
    position robot;
    robot.x = 0;
    robot.y = 0;
    robot.angle = 0;

    int moveCount = 5;

    for (int i = 0; i < moveCount; i++) {
        switch (rand() % 4) {
            case 0:
                forwardMove(&robot);
                break;
            case 1:
                backwardMove(&robot);
                break;
            case 2:
                leftTurn(&robot, LEFT_ANGLE);
                break;
            case 3:
                rightTurn(&robot, RIGHT_ANGLE);
                break;
            default:
                printf("Invalid move!\n");
        }
        printPosition(robot);
    }

    return 0;
}
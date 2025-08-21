//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define TURN_SPEED 0.1
#define MOVE_SPEED 0.2
#define SENSOR_RANGE 0.5

typedef struct {
    double x, y, theta;
} Vector;

Vector robotPosition;
Vector targetPosition;
Vector currentPosition;
double distance;

void move(double speed, double theta) {
    double dx = speed * cos(theta);
    double dy = speed * sin(theta);
    robotPosition.x += dx;
    robotPosition.y += dy;
}

void turn(double speed) {
    robotPosition.theta += speed;
}

int main() {
    srand(time(NULL));
    robotPosition.x = rand() % 20 - 10;
    robotPosition.y = rand() % 20 - 10;
    robotPosition.theta = rand() % 360;

    targetPosition.x = rand() % 20 - 10;
    targetPosition.y = rand() % 20 - 10;

    while (1) {
        currentPosition.x = robotPosition.x;
        currentPosition.y = robotPosition.y;
        currentPosition.theta = robotPosition.theta;

        distance = sqrt(pow(currentPosition.x - targetPosition.x, 2) + pow(currentPosition.y - targetPosition.y, 2));

        if (distance < SENSOR_RANGE) {
            printf("Target reached!\n");
            break;
        }

        double turnSpeed = TURN_SPEED;
        double moveSpeed = MOVE_SPEED;

        if (distance > 5) {
            moveSpeed = MOVE_SPEED;
        } else if (distance > 3) {
            moveSpeed = MOVE_SPEED / 2;
        } else if (distance > 1) {
            moveSpeed = MOVE_SPEED / 4;
        } else {
            moveSpeed = 0;
            turnSpeed = TURN_SPEED / 2;
        }

        Vector direction = {targetPosition.x - currentPosition.x, targetPosition.y - currentPosition.y};
        double directionAngle = atan2(direction.y, direction.x);

        turn(turnSpeed);
        move(moveSpeed, directionAngle);

        printf("Current position: (%lf, %lf, %lf)\n", currentPosition.x, currentPosition.y, currentPosition.theta);
        printf("Distance to target: %lf\n", distance);
    }

    return 0;
}
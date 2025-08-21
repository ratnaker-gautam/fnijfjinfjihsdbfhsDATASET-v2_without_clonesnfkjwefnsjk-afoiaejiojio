//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.1
#define WHEEL_BASE 0.3
#define BODY_LENGTH 0.5
#define BODY_WIDTH 0.2
#define SENSOR_RANGE 0.5
#define SENSOR_WIDTH 0.1
#define SENSOR_HEIGHT 0.05
#define MAX_SPEED 0.5
#define MAX_TORQUE 5.0

typedef struct {
    double x, y, theta;
} Pose;

typedef struct {
    double left, right;
} WheelSpeeds;

Pose pose;
WheelSpeeds speeds;

void setPose(double x, double y, double theta) {
    pose.x = x;
    pose.y = y;
    pose.theta = theta;
}

void setSpeeds(double left, double right) {
    speeds.left = left;
    speeds.right = right;
}

double getX() {
    return pose.x;
}

double getY() {
    return pose.y;
}

double getTheta() {
    return pose.theta;
}

double getLeftSpeed() {
    return speeds.left;
}

double getRightSpeed() {
    return speeds.right;
}

void moveForward() {
    setSpeeds(MAX_SPEED, MAX_SPEED);
}

void turnLeft() {
    setSpeeds(MAX_SPEED, -MAX_SPEED);
}

void turnRight() {
    setSpeeds(-MAX_SPEED, MAX_SPEED);
}

void stop() {
    setSpeeds(0, 0);
}

int main() {
    srand(time(NULL));
    setPose(0, 0, 0);
    setSpeeds(0, 0);

    while (1) {
        double sensorValue = rand() % 101;
        if (sensorValue < 50) {
            printf("Obstacle detected!\n");
            stop();
        } else {
            moveForward();
        }
    }

    return 0;
}
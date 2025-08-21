//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 100
#define MIN_SPEED 10
#define TURN_RATE 0.1
#define WHEEL_BASE 0.3
#define WHEEL_RADIUS 0.05
#define SENSOR_RANGE 0.5
#define SENSOR_WIDTH 30
#define SENSOR_HEIGHT 30
#define SENSOR_DEPTH 30
#define SENSOR_COUNT 20

typedef struct {
    double x, y, z;
} Vector3D;

typedef struct {
    Vector3D position;
    Vector3D direction;
    double speed;
} Robot;

void InitializeRobot(Robot* robot) {
    robot->position.x = 0;
    robot->position.y = 0;
    robot->position.z = 0;
    robot->direction.x = 0;
    robot->direction.y = 0;
    robot->direction.z = 0;
    robot->speed = 0;
}

void MoveRobot(Robot* robot, double deltaTime) {
    double turn = TURN_RATE * deltaTime;
    double speed = robot->speed;
    if (speed > MAX_SPEED) {
        speed = MAX_SPEED;
    } else if (speed < MIN_SPEED) {
        speed = MIN_SPEED;
    }
    robot->direction.y += turn;
    robot->position.x += cos(robot->direction.y) * speed * deltaTime;
    robot->position.z += sin(robot->direction.y) * speed * deltaTime;
}

void UpdateSensors(Robot* robot, double deltaTime) {
    for (int i = 0; i < SENSOR_COUNT; i++) {
        double angle = (2 * PI / SENSOR_COUNT) * i;
        double sensorX = robot->position.x + WHEEL_BASE * cos(angle);
        double sensorY = robot->position.y + WHEEL_BASE * sin(angle);
        double sensorZ = robot->position.z;
        double range = sqrt(pow(sensorX - robot->position.x, 2) + pow(sensorY - robot->position.y, 2) + pow(sensorZ - robot->position.z, 2));
        if (range < SENSOR_RANGE) {
            printf("Obstacle detected at %.2f, %.2f, %.2f\n", sensorX, sensorY, sensorZ);
        }
    }
}

int main() {
    srand(time(NULL));
    Robot robot;
    InitializeRobot(&robot);
    while (1) {
        double deltaTime = 0.1;
        MoveRobot(&robot, deltaTime);
        UpdateSensors(&robot, deltaTime);
    }
    return 0;
}
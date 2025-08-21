//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define ROBOT_SPEED 0.1
#define ROBOT_RADIUS 0.5
#define ROBOT_INIT_POS_X 0
#define ROBOT_INIT_POS_Y 0
#define ROBOT_INIT_ANGLE 0
#define MAX_STEP 1000
#define MIN_STEP -1000

typedef struct {
    double x;
    double y;
    double angle;
} Robot;

void initRobot(Robot* robot) {
    robot->x = ROBOT_INIT_POS_X;
    robot->y = ROBOT_INIT_POS_Y;
    robot->angle = ROBOT_INIT_ANGLE;
}

void moveRobot(Robot* robot) {
    double dx = cos(robot->angle) * ROBOT_SPEED;
    double dy = sin(robot->angle) * ROBOT_SPEED;
    robot->x += dx;
    robot->y += dy;
}

void turnRobot(Robot* robot, double angle) {
    robot->angle += angle;
}

void drawRobot(Robot robot) {
    printf("Robot: (%lf, %lf, %lf)\n", robot.x, robot.y, robot.angle);
}

int main() {
    srand(time(NULL));
    Robot robot;
    initRobot(&robot);
    int step = 0;
    while (step < MAX_STEP) {
        moveRobot(&robot);
        step++;
        if (step % 10 == 0) {
            turnRobot(&robot, rand() % 90 - 45);
        }
        drawRobot(robot);
        sleep(1);
    }
    return 0;
}
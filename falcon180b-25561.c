//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define ROBOT_SPEED 0.1
#define ROBOT_RADIUS 0.1
#define ROBOT_INIT_POSITION (3.0, 4.0)
#define ROBOT_INIT_ANGLE 0.0

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point position;
    double angle;
} Robot;

void move_robot(Robot* robot, double dx, double dy, double da) {
    robot->position.x += dx * cos(robot->angle) - dy * sin(robot->angle);
    robot->position.y += dx * sin(robot->angle) + dy * cos(robot->angle);
    robot->angle += da;
}

void turn_robot(Robot* robot, double da) {
    robot->angle += da;
}

void draw_robot(Robot robot) {
    double x = robot.position.x;
    double y = robot.position.y;
    double angle = robot.angle;
    double r = ROBOT_RADIUS;
    double lx = x - r * cos(angle);
    double ly = y - r * sin(angle);
    double rx = x + r * cos(angle + PI);
    double ry = y + r * sin(angle + PI);
    printf("robot: (%g, %g) -> (%g, %g) -> (%g, %g)\n",
           x, y, lx, ly, rx, ry);
}

int main() {
    Robot robot = { ROBOT_INIT_POSITION, ROBOT_INIT_ANGLE };
    Point target = { 0.0, 0.0 };
    int steps = 0;

    while (1) {
        draw_robot(robot);
        printf("steps: %d\n", steps++);

        double dx = target.x - robot.position.x;
        double dy = target.y - robot.position.y;
        double da = atan2(dy, dx);
        double dist = sqrt(dx*dx + dy*dy);

        if (dist < ROBOT_RADIUS) {
            // Reached the target
            break;
        }

        double vx = ROBOT_SPEED * cos(da);
        double vy = ROBOT_SPEED * sin(da);
        move_robot(&robot, vx, vy, da);
    }

    return 0;
}
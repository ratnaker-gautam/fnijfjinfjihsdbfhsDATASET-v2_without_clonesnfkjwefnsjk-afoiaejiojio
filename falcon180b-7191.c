//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point position;
    Point velocity;
    double radius;
} Robot;

void init_robot(Robot *robot, double x, double y, double vx, double vy, double r) {
    robot->position.x = x;
    robot->position.y = y;
    robot->velocity.x = vx;
    robot->velocity.y = vy;
    robot->radius = r;
}

void move_robot(Robot *robot, double dt) {
    double dx = robot->velocity.x * dt;
    double dy = robot->velocity.y * dt;
    robot->position.x += dx;
    robot->position.y += dy;
}

void draw_robot(Robot robot) {
    printf("%.2f, %.2f\n", robot.position.x, robot.position.y);
}

int main() {
    srand(time(NULL));

    Robot robot;
    init_robot(&robot, 0, 0, 0, 0, 1);

    int num_steps = 100;
    double step_size = 2 * PI / num_steps;

    for (int i = 0; i < num_steps; i++) {
        double angle = i * step_size;
        double vx = cos(angle) * 0.1;
        double vy = sin(angle) * 0.1;
        move_robot(&robot, 0.1);
        draw_robot(robot);
    }

    return 0;
}
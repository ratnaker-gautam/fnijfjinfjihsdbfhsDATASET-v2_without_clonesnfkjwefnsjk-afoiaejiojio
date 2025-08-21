//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define PI 3.14159265358979323846
#define MAX_TIME 5000

struct Vector2 {
    double x;
    double y;
};

struct Robot {
    struct Vector2 position;
    double heading;
    double speed;
};

void move(struct Robot *robot, double deltaTime) {
    double distance = robot->speed * deltaTime;
    double newX = robot->position.x + distance * cos(robot->heading);
    double newY = robot->position.y + distance * sin(robot->heading);
    robot->position.x = newX;
    robot->position.y = newY;
}

void turn(struct Robot *robot, double deltaTime) {
    robot->heading += robot->speed * deltaTime;
    if (robot->heading > 2 * PI) {
        robot->heading -= 2 * PI;
    }
    else if (robot->heading < 0) {
        robot->heading += 2 * PI;
    }
}

int main() {
    srand(time(NULL));
    struct Robot robot = {
       .position = {0, 0},
       .heading = rand() % 2 * PI,
       .speed = rand() % 5 + 1
    };
    double time = 0;
    while (time < MAX_TIME) {
        double deltaTime = 0.1;
        if (time + deltaTime > MAX_TIME) {
            deltaTime = MAX_TIME - time;
        }
        move(&robot, deltaTime);
        turn(&robot, deltaTime);
        time += deltaTime;
        printf("%.2f %.2f %.2f\n", robot.position.x, robot.position.y, robot.heading);
    }
    return 0;
}
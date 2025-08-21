//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point current;
    Point target;
    double speed;
    double angle;
    int direction;
    double time;
} Robot;

void init_robot(Robot* robot, double x, double y, double angle) {
    robot->current.x = x;
    robot->current.y = y;
    robot->target.x = 0;
    robot->target.y = 0;
    robot->speed = 0;
    robot->angle = angle;
    robot->direction = 1;
    robot->time = 0;
}

void move_robot(Robot* robot) {
    double dx = robot->target.x - robot->current.x;
    double dy = robot->target.y - robot->current.y;
    double dist = sqrt(dx * dx + dy * dy);

    if (dist > 0.1) {
        double angle = atan2(dy, dx);
        double speed = dist / 5;

        if (robot->speed < speed) {
            robot->speed += 0.1;
        } else if (robot->speed > speed) {
            robot->speed -= 0.1;
        }

        robot->angle = angle;
        robot->current.x += robot->speed * cos(angle);
        robot->current.y += robot->speed * sin(angle);
    } else {
        robot->speed = 0;
    }

    robot->time += 0.1;

    if (robot->time > 10) {
        robot->direction *= -1;
        robot->time = 0;
    }
}

void draw_robot(Robot* robot) {
    int x = (int)robot->current.x;
    int y = (int)robot->current.y;

    if (robot->direction == 1) {
        printf(">");
    } else {
        printf("<");
    }

    for (int i = 0; i < 3; i++) {
        printf("-");
    }

    printf("\n");
}

int main() {
    Robot robot;
    init_robot(&robot, 0, 0, 0);

    while (1) {
        system("clear");
        draw_robot(&robot);
        move_robot(&robot);
        usleep(100000);
    }

    return 0;
}
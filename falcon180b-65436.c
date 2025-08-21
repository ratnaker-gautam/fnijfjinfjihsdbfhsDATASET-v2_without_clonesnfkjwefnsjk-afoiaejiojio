//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROBOTS 10
#define MAX_SPEED 100
#define MAX_ACCELERATION 10
#define MAX_RADIUS 100

typedef struct {
    int id;
    int x, y;
    int speed;
    int acceleration;
    int radius;
} Robot;

void initRobot(Robot *robot) {
    robot->id = rand() % MAX_ROBOTS;
    robot->x = rand() % 200 - 100;
    robot->y = rand() % 200 - 100;
    robot->speed = rand() % MAX_SPEED + 1;
    robot->acceleration = rand() % MAX_ACCELERATION + 1;
    robot->radius = rand() % MAX_RADIUS + 1;
}

void moveRobot(Robot *robot) {
    int dx = robot->x + robot->speed * cos(robot->y / robot->radius);
    int dy = robot->y + robot->speed * sin(robot->y / robot->radius);

    if (dx < 0) {
        dx = 0;
    } else if (dx > 199) {
        dx = 199;
    }

    if (dy < 0) {
        dy = 0;
    } else if (dy > 199) {
        dy = 199;
    }

    robot->x = dx;
    robot->y = dy;
}

void drawRobot(Robot *robot, char *canvas) {
    int x = robot->x * 2 + 100;
    int y = robot->y * 2 + 100;

    for (int i = 0; i < robot->radius; i++) {
        canvas[y - i] = '*';
        canvas[y + i] = '*';
        canvas[x - i] = '*';
        canvas[x + i] = '*';
    }
}

int main() {
    srand(time(NULL));

    Robot robots[MAX_ROBOTS];
    char canvas[200][200];

    for (int i = 0; i < MAX_ROBOTS; i++) {
        initRobot(&robots[i]);
    }

    while (1) {
        system("clear");

        for (int i = 0; i < MAX_ROBOTS; i++) {
            drawRobot(&robots[i], canvas);
        }

        for (int i = 0; i < MAX_ROBOTS; i++) {
            moveRobot(&robots[i]);
        }

        for (int i = 0; i < MAX_ROBOTS; i++) {
            drawRobot(&robots[i], canvas);
        }

        usleep(100000);
    }

    return 0;
}
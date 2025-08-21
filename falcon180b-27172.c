//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 10
#define MAX_Y 10
#define MAX_STEPS 1000
#define MAX_SPEED 10

typedef struct {
    int x;
    int y;
    int steps;
    int speed;
    int direction;
} Robot;

void initialize_robot(Robot *robot) {
    robot->x = rand() % MAX_X;
    robot->y = rand() % MAX_Y;
    robot->steps = 0;
    robot->speed = rand() % MAX_SPEED + 1;
    robot->direction = rand() % 4;
}

void move_robot(Robot *robot, int steps) {
    int dx, dy;

    switch (robot->direction) {
        case 0:
            dy = -1;
            dx = 0;
            break;
        case 1:
            dy = 0;
            dx = 1;
            break;
        case 2:
            dy = 1;
            dx = 0;
            break;
        case 3:
            dy = 0;
            dx = -1;
            break;
    }

    robot->x += dx * steps;
    robot->y += dy * steps;

    if (robot->x < 0) {
        robot->x = MAX_X - 1;
    } else if (robot->x >= MAX_X) {
        robot->x = 0;
    }

    if (robot->y < 0) {
        robot->y = MAX_Y - 1;
    } else if (robot->y >= MAX_Y) {
        robot->y = 0;
    }

    robot->steps += steps;
}

int main() {
    srand(time(NULL));

    Robot robot;
    initialize_robot(&robot);

    int max_steps = MAX_STEPS;

    while (robot.steps < max_steps) {
        int steps = rand() % 10 + 1;
        move_robot(&robot, steps);

        printf("Robot is at position (%d,%d) after %d steps.\n",
               robot.x, robot.y, robot.steps);

        if (robot.steps % 100 == 0) {
            printf("Robot is tired, taking a break...\n");
            sleep(1);
        }
    }

    printf("Robot reached its destination after %d steps.\n", robot.steps);

    return 0;
}
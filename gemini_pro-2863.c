//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROBOT_WIDTH 10
#define ROBOT_HEIGHT 10

#define MAX_X 100
#define MAX_Y 100

typedef struct {
    int x;
    int y;
} point_t;

typedef struct {
    point_t position;
    int direction; // 0: up, 1: right, 2: down, 3: left
} robot_t;

void init_robot(robot_t *robot) {
    robot->position.x = rand() % MAX_X;
    robot->position.y = rand() % MAX_Y;
    robot->direction = rand() % 4;
}

void move_robot(robot_t *robot) {
    switch (robot->direction) {
        case 0: // up
            robot->position.y--;
            break;
        case 1: // right
            robot->position.x++;
            break;
        case 2: // down
            robot->position.y++;
            break;
        case 3: // left
            robot->position.x--;
            break;
    }

    // wrap around the edges of the world
    if (robot->position.x < 0) {
        robot->position.x = MAX_X - 1;
    } else if (robot->position.x >= MAX_X) {
        robot->position.x = 0;
    }

    if (robot->position.y < 0) {
        robot->position.y = MAX_Y - 1;
    } else if (robot->position.y >= MAX_Y) {
        robot->position.y = 0;
    }
}

void turn_robot(robot_t *robot) {
    robot->direction = (robot->direction + 1) % 4;
}

void print_robot(robot_t *robot) {
    for (int i = 0; i < ROBOT_HEIGHT; i++) {
        for (int j = 0; j < ROBOT_WIDTH; j++) {
            if (robot->position.x + j >= 0 && robot->position.x + j < MAX_X && robot->position.y + i >= 0 && robot->position.y + i < MAX_Y) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    robot_t robot;
    init_robot(&robot);

    while (1) {
        print_robot(&robot);

        // move the robot
        if (rand() % 2 == 0) {
            move_robot(&robot);
        }

        // turn the robot
        if (rand() % 4 == 0) {
            turn_robot(&robot);
        }
    }

    return 0;
}
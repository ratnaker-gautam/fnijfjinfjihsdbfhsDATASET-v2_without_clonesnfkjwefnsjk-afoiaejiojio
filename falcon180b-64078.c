//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define NUM_ROBOTS 5

typedef struct {
    int x, y;
    int direction;
} Robot;

void init_robot(Robot *robot) {
    robot->x = rand() % WIDTH;
    robot->y = rand() % HEIGHT;
    robot->direction = rand() % 4;
}

void print_robot(Robot robot) {
    switch (robot.direction) {
        case 0:
            printf("-^-");
            break;
        case 1:
            printf("-v-");
            break;
        case 2:
            printf(">^<");
            break;
        case 3:
            printf("v>");
            break;
    }
}

void move_robot(Robot *robot, int dx, int dy) {
    int new_x = robot->x + dx;
    int new_y = robot->y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        robot->x = new_x;
        robot->y = new_y;
    } else {
        robot->direction = (robot->direction + 1) % 4;
    }
}

int main() {
    srand(time(NULL));

    Robot robots[NUM_ROBOTS];

    for (int i = 0; i < NUM_ROBOTS; i++) {
        init_robot(&robots[i]);
    }

    while (1) {
        system("clear");

        for (int i = 0; i < NUM_ROBOTS; i++) {
            print_robot(robots[i]);
        }

        for (int i = 0; i < NUM_ROBOTS; i++) {
            int dx = 0, dy = 0;

            if (robots[i].direction == 0) {
                dy = -1;
            } else if (robots[i].direction == 1) {
                dy = 1;
            } else if (robots[i].direction == 2) {
                dx = -1;
            } else if (robots[i].direction == 3) {
                dx = 1;
            }

            move_robot(&robots[i], dx, dy);
        }

        usleep(100000);
    }

    return 0;
}
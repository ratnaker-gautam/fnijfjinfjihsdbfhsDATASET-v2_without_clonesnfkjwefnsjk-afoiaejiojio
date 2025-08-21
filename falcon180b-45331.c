//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROBOTS 10
#define BOARD_SIZE 10

enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
};

struct robot {
    int x, y;
    int dir;
    int speed;
};

void init_robots(struct robot* robots, int num_robots) {
    for (int i = 0; i < num_robots; i++) {
        robots[i].x = rand() % BOARD_SIZE;
        robots[i].y = rand() % BOARD_SIZE;
        robots[i].dir = rand() % 4;
        robots[i].speed = rand() % 5 + 1;
    }
}

void move_robot(struct robot* robot) {
    switch (robot->dir) {
        case UP:
            robot->y--;
            break;
        case DOWN:
            robot->y++;
            break;
        case LEFT:
            robot->x--;
            break;
        case RIGHT:
            robot->x++;
            break;
        default:
            break;
    }
}

int main() {
    srand(time(NULL));

    struct robot robots[NUM_ROBOTS];
    init_robots(robots, NUM_ROBOTS);

    int game_over = 0;
    while (!game_over) {
        for (int i = 0; i < NUM_ROBOTS; i++) {
            if (robots[i].x < 0 || robots[i].x >= BOARD_SIZE ||
                robots[i].y < 0 || robots[i].y >= BOARD_SIZE) {
                game_over = 1;
            }
        }

        for (int i = 0; i < NUM_ROBOTS; i++) {
            move_robot(&robots[i]);
        }
    }

    return 0;
}
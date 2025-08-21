//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define NUM_ROBOTS 5

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

enum state {
    IDLE,
    MOVING
};

struct robot {
    int row;
    int col;
    enum direction dir;
    enum state state;
};

void init_robot(struct robot *r) {
    r->row = rand() % ROWS;
    r->col = rand() % COLS;
    r->dir = rand() % 4;
    r->state = IDLE;
}

void move_robot(struct robot *r) {
    switch (r->dir) {
        case UP:
            r->row--;
            break;
        case DOWN:
            r->row++;
            break;
        case LEFT:
            r->col--;
            break;
        case RIGHT:
            r->col++;
            break;
    }
}

int main() {
    srand(time(NULL));

    struct robot robots[NUM_ROBOTS];

    for (int i = 0; i < NUM_ROBOTS; i++) {
        init_robot(&robots[i]);
    }

    while (1) {
        for (int i = 0; i < NUM_ROBOTS; i++) {
            if (robots[i].state == IDLE) {
                int count = 0;
                while (count < 10) {
                    move_robot(&robots[i]);
                    count++;
                }
                robots[i].state = MOVING;
            } else if (robots[i].state == MOVING) {
                if (robots[i].row < 0 || robots[i].row >= ROWS || robots[i].col < 0 || robots[i].col >= COLS) {
                    init_robot(&robots[i]);
                } else {
                    robots[i].state = IDLE;
                }
            }
        }

        system("clear");
        for (int i = 0; i < NUM_ROBOTS; i++) {
            printf("Robot %d: (%d, %d)\n", i + 1, robots[i].row, robots[i].col);
        }
        sleep(1);
    }

    return 0;
}
//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 25
#define HEIGHT 25
#define NUM_ROBOTS 5

enum Direction { UP, DOWN, LEFT, RIGHT };

struct Robot {
    int x, y;
    enum Direction dir;
};

void init_robot(struct Robot* r) {
    r->x = rand() % WIDTH;
    r->y = rand() % HEIGHT;
    r->dir = rand() % 4;
}

void move_robot(struct Robot* r) {
    switch (r->dir) {
        case UP:
            r->y--;
            break;
        case DOWN:
            r->y++;
            break;
        case LEFT:
            r->x--;
            break;
        case RIGHT:
            r->x++;
            break;
    }
}

int main() {
    srand(time(NULL));

    struct Robot robots[NUM_ROBOTS];

    for (int i = 0; i < NUM_ROBOTS; i++) {
        init_robot(&robots[i]);
    }

    while (1) {
        system("clear");

        for (int i = 0; i < NUM_ROBOTS; i++) {
            printf("%c", '@' + i % 6);
        }

        for (int i = 0; i < NUM_ROBOTS; i++) {
            move_robot(&robots[i]);

            if (robots[i].x < 0 || robots[i].x >= WIDTH ||
                robots[i].y < 0 || robots[i].y >= HEIGHT) {
                init_robot(&robots[i]);
            }
        }

        for (int i = 0; i < NUM_ROBOTS; i++) {
            printf("%c", '@' + i % 6);
        }

        usleep(100000);
    }

    return 0;
}
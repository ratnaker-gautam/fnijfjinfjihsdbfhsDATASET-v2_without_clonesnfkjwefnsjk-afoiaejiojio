//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROBOTS 5
#define MAX_MOVES 4
#define MIN_DISTANCE 10
#define MAX_DISTANCE 100
#define SLEEP_TIME 1000

typedef struct {
    int id;
    int x;
    int y;
    int direction;
    int moves_left;
} Robot;

void init_robot(Robot *r, int id, int x, int y, int direction) {
    r->id = id;
    r->x = x;
    r->y = y;
    r->direction = direction;
    r->moves_left = rand() % MAX_MOVES + 1;
}

void move_robot(Robot *r, int dx, int dy) {
    if (r->moves_left > 0) {
        r->moves_left--;
        r->x += dx;
        r->y += dy;
    }
}

int get_distance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

void print_robot(Robot *r) {
    printf("Robot %d: x=%d, y=%d, direction=%d, moves_left=%d\n", r->id, r->x, r->y, r->direction, r->moves_left);
}

int main() {
    srand(time(NULL));

    Robot robots[NUM_ROBOTS];
    for (int i = 0; i < NUM_ROBOTS; i++) {
        init_robot(&robots[i], i, rand() % 500 + 1, rand() % 500 + 1, rand() % 4);
    }

    while (1) {
        for (int i = 0; i < NUM_ROBOTS; i++) {
            print_robot(&robots[i]);
        }

        for (int i = 0; i < NUM_ROBOTS; i++) {
            int dx = 0, dy = 0;
            int target_x = robots[i].x;
            int target_y = robots[i].y;

            if (robots[i].moves_left > 0) {
                int distance = get_distance(robots[i].x, robots[i].y, target_x, target_y);
                if (distance > MIN_DISTANCE) {
                    dx = (target_x - robots[i].x) / distance;
                    dy = (target_y - robots[i].y) / distance;
                }
            }

            move_robot(&robots[i], dx, dy);

            if (robots[i].moves_left == 0) {
                robots[i].direction = (robots[i].direction + 1) % 4;
                robots[i].moves_left = rand() % MAX_MOVES + 1;
            }

            if (get_distance(robots[i].x, robots[i].y, target_x, target_y) <= MIN_DISTANCE) {
                target_x = rand() % 500 + 1;
                target_y = rand() % 500 + 1;
            }
        }

        sleep(SLEEP_TIME);
    }

    return 0;
}
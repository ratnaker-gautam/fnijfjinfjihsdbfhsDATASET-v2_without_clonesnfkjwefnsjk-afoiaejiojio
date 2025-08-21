//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 10
#define MAX_Y 10

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point current_position;
    point target_position;
    int direction; // 0: up, 1: right, 2: down, 3: left
} robot;

void init_robot(robot *r) {
    r->current_position.x = rand() % MAX_X;
    r->current_position.y = rand() % MAX_Y;
    r->target_position.x = rand() % MAX_X;
    r->target_position.y = rand() % MAX_Y;
    r->direction = rand() % 4;
}

void print_robot(robot *r) {
    printf("Robot position: (%d, %d)\n", r->current_position.x, r->current_position.y);
    printf("Robot target position: (%d, %d)\n", r->target_position.x, r->target_position.y);
    printf("Robot direction: %d\n", r->direction);
}

void move_robot(robot *r) {
    switch (r->direction) {
        case 0: // up
            if (r->current_position.y > 0) {
                r->current_position.y--;
            }
            break;
        case 1: // right
            if (r->current_position.x < MAX_X - 1) {
                r->current_position.x++;
            }
            break;
        case 2: // down
            if (r->current_position.y < MAX_Y - 1) {
                r->current_position.y++;
            }
            break;
        case 3: // left
            if (r->current_position.x > 0) {
                r->current_position.x--;
            }
            break;
    }
}

void turn_robot(robot *r, int direction) {
    r->direction = (r->direction + direction) % 4;
}

int main() {
    srand(time(NULL));

    robot r;
    init_robot(&r);

    while (r.current_position.x != r.target_position.x || r.current_position.y != r.target_position.y) {
        print_robot(&r);

        if (r.current_position.x < r.target_position.x) {
            turn_robot(&r, 1);
        } else if (r.current_position.x > r.target_position.x) {
            turn_robot(&r, 3);
        } else if (r.current_position.y < r.target_position.y) {
            turn_robot(&r, 0);
        } else if (r.current_position.y > r.target_position.y) {
            turn_robot(&r, 2);
        }

        move_robot(&r);
    }

    printf("Robot has reached its target position: (%d, %d)\n", r.target_position.x, r.target_position.y);

    return 0;
}
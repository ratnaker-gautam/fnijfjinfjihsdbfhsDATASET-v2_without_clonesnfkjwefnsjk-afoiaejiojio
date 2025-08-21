//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 10
#define MAX_Y 10

typedef struct {
    int x;
    int y;
} position;

typedef struct {
    position current_position;
    char facing; // 'N', 'E', 'S', 'W'
} robot;

void init_robot(robot *r) {
    r->current_position.x = rand() % MAX_X;
    r->current_position.y = rand() % MAX_Y;
    r->facing = 'N';
}

void print_robot(robot *r) {
    printf("Robot is at (%d, %d) facing %c\n", r->current_position.x, r->current_position.y, r->facing);
}

void move_robot(robot *r, char direction) {
    switch (direction) {
        case 'N':
            r->current_position.y++;
            break;
        case 'E':
            r->current_position.x++;
            break;
        case 'S':
            r->current_position.y--;
            break;
        case 'W':
            r->current_position.x--;
            break;
    }
}

void turn_robot(robot *r, char direction) {
    switch (direction) {
        case 'L':
            switch (r->facing) {
                case 'N':
                    r->facing = 'W';
                    break;
                case 'E':
                    r->facing = 'N';
                    break;
                case 'S':
                    r->facing = 'E';
                    break;
                case 'W':
                    r->facing = 'S';
                    break;
            }
            break;
        case 'R':
            switch (r->facing) {
                case 'N':
                    r->facing = 'E';
                    break;
                case 'E':
                    r->facing = 'S';
                    break;
                case 'S':
                    r->facing = 'W';
                    break;
                case 'W':
                    r->facing = 'N';
                    break;
            }
            break;
    }
}

int main() {
    srand(time(NULL));

    robot r;
    init_robot(&r);
    print_robot(&r);

    char moves[] = "NESWNELW";
    for (int i = 0; i < strlen(moves); i++) {
        if (moves[i] == 'N' || moves[i] == 'E' || moves[i] == 'S' || moves[i] == 'W') {
            move_robot(&r, moves[i]);
        } else if (moves[i] == 'L' || moves[i] == 'R') {
            turn_robot(&r, moves[i]);
        }
        print_robot(&r);
    }

    return 0;
}
//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define INITIAL_X 0
#define INITIAL_Y 0

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
} Direction;

void print_grid(Position robot, int grid_size) {
    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            if (i == robot.y && j == robot.x) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

Position move_robot(Position robot, Direction dir) {
    switch (dir) {
        case UP:
            if (robot.y > 0) robot.y--;
            break;
        case DOWN:
            if (robot.y < GRID_SIZE - 1) robot.y++;
            break;
        case LEFT:
            if (robot.x > 0) robot.x--;
            break;
        case RIGHT:
            if (robot.x < GRID_SIZE - 1) robot.x++;
            break;
        default:
            break;
    }
    return robot;
}

Direction get_direction() {
    char command;
    printf("Enter command (W/A/S/D for Up/Left/Down/Right, Q to Quit): ");
    command = getchar();
    while (getchar() != '\n'); // Clear input buffer
    switch (command) {
        case 'W':
        case 'w':
            return UP;
        case 'S':
        case 's':
            return DOWN;
        case 'A':
        case 'a':
            return LEFT;
        case 'D':
        case 'd':
            return RIGHT;
        case 'Q':
        case 'q':
            exit(0);
        default:
            return NONE;
    }
}

int main() {
    Position robot = {INITIAL_X, INITIAL_Y};
    Direction dir;

    while (1) {
        print_grid(robot, GRID_SIZE);
        dir = get_direction();
        robot = move_robot(robot, dir);
        usleep(200000); // Sleep for 200 milliseconds to slow down the movement
    }

    return 0;
}
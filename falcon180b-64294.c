//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define WALL '#'
#define PATH '.'
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9
#define ROBOT_X 0
#define ROBOT_Y 0
#define ROBOT_CHAR 'R'
#define MAX_STEPS 500

int maze[ROWS][COLS];
int steps;
int robot_x, robot_y;

void init_maze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = WALL;
        }
    }

    maze[0][0] = PATH;
    maze[ROWS - 1][COLS - 1] = PATH;
}

void print_maze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int x, int y) {
    if (x >= 0 && x < ROWS && y >= 0 && y < COLS && maze[x][y] == PATH) {
        return 1;
    }
    return 0;
}

void move_robot(int dx, int dy) {
    if (is_valid_move(robot_x + dx, robot_y + dy)) {
        robot_x += dx;
        robot_y += dy;
        maze[robot_x][robot_y] = ROBOT_CHAR;
    }
}

int main() {
    srand(time(NULL));

    init_maze();

    while (steps < MAX_STEPS) {
        print_maze();

        int dir = rand() % 4;
        switch (dir) {
            case 0:
                move_robot(0, 1);
                break;
            case 1:
                move_robot(1, 0);
                break;
            case 2:
                move_robot(0, -1);
                break;
            case 3:
                move_robot(-1, 0);
                break;
        }

        if (robot_x == END_X && robot_y == END_Y) {
            printf("Robot reached the end!\n");
            break;
        }

        steps++;
    }

    return 0;
}
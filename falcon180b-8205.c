//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define DELAY 100000

void draw_maze(int maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

void move_robot(int maze[ROWS][COLS], int x, int y, int dx, int dy) {
    int nx = x + dx, ny = y + dy;
    if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS && maze[ny][nx] == 0) {
        x = nx;
        y = ny;
    }
}

int main() {
    int maze[ROWS][COLS];
    int x = 0, y = 0, dx = 1, dy = 0;
    int i, j;

    srand(time(NULL));

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    while (1) {
        system("clear");
        draw_maze(maze);
        printf("Robot is at (%d, %d)\n", x, y);

        move_robot(maze, x, y, dx, dy);

        usleep(DELAY);

        if (maze[y][x] == 2) {
            printf("You reached the end of the maze!\n");
            break;
        }
    }

    return 0;
}
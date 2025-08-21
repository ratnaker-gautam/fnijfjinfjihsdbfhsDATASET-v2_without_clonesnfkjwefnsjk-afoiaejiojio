//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

void draw_maze(char maze[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];

    // Initialize maze with all walls
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }

    // Carve out a path through the maze
    int start_x = rand() % ROWS;
    int start_y = rand() % COLS;
    maze[start_x][start_y] = 0;

    int x = start_x;
    int y = start_y;
    int dir = rand() % 4; // 0 = up, 1 = right, 2 = down, 3 = left

    while (1) {
        switch (dir) {
            case 0: // up
                if ((y - 1) >= 0 && maze[x][y - 1] == 1) {
                    maze[x][y - 1] = 0;
                    y--;
                } else {
                    dir = rand() % 4;
                }
                break;
            case 1: // right
                if ((x + 1) < COLS && maze[x + 1][y] == 1) {
                    maze[x + 1][y] = 0;
                    x++;
                } else {
                    dir = rand() % 4;
                }
                break;
            case 2: // down
                if ((y + 1) < ROWS && maze[x][y + 1] == 1) {
                    maze[x][y + 1] = 0;
                    y++;
                } else {
                    dir = rand() % 4;
                }
                break;
            case 3: // left
                if ((x - 1) >= 0 && maze[x - 1][y] == 1) {
                    maze[x - 1][y] = 0;
                    x--;
                } else {
                    dir = rand() % 4;
                }
                break;
        }

        draw_maze(maze);

        if (x == start_x && y == start_y) {
            break;
        }
    }

    return 0;
}
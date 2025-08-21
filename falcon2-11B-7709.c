//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_maze(int maze[100][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int rows = 20;
    int cols = 20;
    int maze[rows][cols];

    srand(time(NULL));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    print_maze(maze, rows, cols);

    int dir = 0;
    int x = 10;
    int y = 10;

    while (1) {
        printf("Current position: (%d, %d)\n", x, y);
        printf("Move left, right, up, or down? ");
        char move = getchar();
        switch (move) {
            case 'a':
                x--;
                if (x < 0) {
                    x = cols - 1;
                }
                break;
            case 'd':
                x++;
                if (x >= cols) {
                    x = 0;
                }
                break;
            case 'w':
                y--;
                if (y < 0) {
                    y = rows - 1;
                }
                break;
            case's':
                y++;
                if (y >= rows) {
                    y = 0;
                }
                break;
            default:
                break;
        }
        maze[y][x] = 1;
        print_maze(maze, rows, cols);
    }

    return 0;
}
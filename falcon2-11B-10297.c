//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool is_wall(int x, int y) {
    return (x < 0 || x >= 10 || y < 0 || y >= 10);
}

void print_maze(int maze[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (maze[i][j] == 1)
                printf("1");
            else if (maze[i][j] == 0)
                printf("0");
            else
                printf(" ");
        }
        printf("\n");
    }
}

void generate_maze(int maze[10][10]) {
    int i, j;
    int x = 0;
    int y = 0;
    int dir = 0;
    int dir_chg = 0;
    int walls_enc = 0;

    while (walls_enc < 100) {
        if (is_wall(x, y)) {
            dir_chg = 0;
        } else {
            maze[x][y] = 1;
            walls_enc++;
            if (dir_chg) {
                dir_chg = 0;
                if (dir == 0)
                    dir = 1;
                else if (dir == 1)
                    dir = 2;
                else if (dir == 2)
                    dir = 3;
                else if (dir == 3)
                    dir = 0;
            }
            dir_chg = 1;
            if (dir == 0) {
                x++;
            } else if (dir == 1) {
                y++;
            } else if (dir == 2) {
                x--;
            } else if (dir == 3) {
                y--;
            }
        }
    }
}

int main() {
    int maze[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = 0;
        }
    }
    generate_maze(maze);
    print_maze(maze);
    return 0;
}
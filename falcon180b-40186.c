//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int maze[20][20];
int startx, starty;
int endx, endy;

void init_maze() {
    int i, j;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            maze[i][j] = 1;
        }
    }
    startx = rand() % 20;
    starty = rand() % 20;
    endx = rand() % 20;
    endy = rand() % 20;
    maze[startx][starty] = 0;
    maze[endx][endy] = 0;
}

void print_maze() {
    int i, j;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    if (x >= 0 && x < 20 && y >= 0 && y < 20) {
        return 1;
    }
    return 0;
}

void generate_maze() {
    int i, j;
    int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int k = rand() % 4;
    int x = startx + dir[k][0];
    int y = starty + dir[k][1];
    maze[x][y] = 0;
    while (1) {
        int count = 0;
        int nx, ny;
        for (i = 0; i < 4; i++) {
            if (i!= k && is_valid(x + dir[i][0], y + dir[i][1]) && maze[x + dir[i][0]][y + dir[i][1]] == 1) {
                count++;
            }
        }
        if (count == 0) {
            break;
        }
        k = rand() % count;
        for (i = 0; i < 4; i++) {
            if (is_valid(x + dir[i][0], y + dir[i][1]) && maze[x + dir[i][0]][y + dir[i][1]] == 1) {
                nx = x + dir[i][0];
                ny = y + dir[i][1];
                maze[nx][ny] = 0;
                x = nx;
                y = ny;
                break;
            }
        }
    }
}

int main() {
    srand(time(0));
    init_maze();
    generate_maze();
    print_maze();
    return 0;
}
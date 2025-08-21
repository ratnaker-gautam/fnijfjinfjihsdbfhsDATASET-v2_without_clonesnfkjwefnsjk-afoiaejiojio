//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

typedef struct {
    int x, y;
} Point;

int maze[ROWS][COLS] = {0};

void initMaze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }
}

void printMaze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generateMaze(int startX, int startY) {
    srand(time(NULL));
    Point curr = {startX, startY};
    Point prev = {-1, -1};
    int dir = rand() % 4;
    while (1) {
        int x = curr.x;
        int y = curr.y;
        switch (dir) {
            case 0:
                if (y > 0 && maze[x][y - 1] == 1) {
                    curr.y--;
                }
                break;
            case 1:
                if (y < COLS - 1 && maze[x][y + 1] == 1) {
                    curr.y++;
                }
                break;
            case 2:
                if (x > 0 && maze[x - 1][y] == 1) {
                    curr.x--;
                }
                break;
            case 3:
                if (x < ROWS - 1 && maze[x + 1][y] == 1) {
                    curr.x++;
                }
                break;
        }
        if (curr.x < 0 || curr.x >= ROWS || curr.y < 0 || curr.y >= COLS) {
            break;
        }
        if (maze[curr.x][curr.y] == 1) {
            curr.x = prev.x;
            curr.y = prev.y;
        } else {
            maze[curr.x][curr.y] = 1;
            maze[prev.x][prev.y] = 1;
            prev = curr;
        }
    }
}

int main() {
    initMaze();
    generateMaze(0, 0);
    printMaze();
    return 0;
}
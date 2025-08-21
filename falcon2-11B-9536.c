//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int maze[100][100];
int start[2];
int end[2];
int x;
int y;
int direction;
int flag;

void display(int a, int b) {
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            if (i == start[0] && j == start[1]) {
                printf("S");
            } else if (i == end[0] && j == end[1]) {
                printf("E");
            } else if (maze[i][j] == 1) {
                printf(".");
            } else if (maze[i][j] == 2) {
                printf("X");
            }
        }
        printf("\n");
    }
}

void set_maze(int a, int b) {
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            maze[i][j] = 0;
        }
    }
    maze[start[0]][start[1]] = 1;
    maze[end[0]][end[1]] = 2;
}

bool is_valid(int x, int y) {
    if (x >= 0 && x < 100 && y >= 0 && y < 100 && maze[x][y] == 0) {
        return true;
    }
    return false;
}

void find_path() {
    if (direction == 0 && x!= start[0] && y!= start[1]) {
        x += 1;
    } else if (direction == 1 && x!= start[0] && y!= start[1]) {
        x -= 1;
    } else if (direction == 2 && x!= end[0] && y!= end[1]) {
        y += 1;
    } else if (direction == 3 && x!= end[0] && y!= end[1]) {
        y -= 1;
    }
    maze[x][y] = 1;
}

void find_route() {
    display(100, 100);
    x = start[0];
    y = start[1];
    direction = 0;
    flag = 0;
    while (maze[x][y]!= 2) {
        find_path();
        if (flag == 0 && is_valid(x, y + 1) && maze[x][y + 1] == 0) {
            direction = 2;
            flag = 1;
        } else if (flag == 0 && is_valid(x, y - 1) && maze[x][y - 1] == 0) {
            direction = 3;
            flag = 1;
        } else if (flag == 0 && is_valid(x + 1, y) && maze[x + 1][y] == 0) {
            direction = 0;
            flag = 1;
        } else if (flag == 0 && is_valid(x - 1, y) && maze[x - 1][y] == 0) {
            direction = 1;
            flag = 1;
        }
        display(100, 100);
    }
    if (maze[x][y] == 1) {
        direction = 1;
        while (direction!= 0) {
            x -= 1;
            y -= 1;
            maze[x][y] = 1;
            direction = 0;
        }
        display(100, 100);
    }
    if (maze[x][y] == 2) {
        display(100, 100);
    }
}

int main() {
    set_maze(100, 100);
    find_route();
    return 0;
}
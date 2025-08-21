//Falcon-180B DATASET v1.0 Category: Educational ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int maze[SIZE][SIZE];
int path[SIZE][SIZE];
int start_x, start_y, end_x, end_y;
int curr_x, curr_y;
int steps;

void create_maze() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

void find_path() {
    int dir[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    int count = 0;
    int k = rand() % 4;
    path[curr_x][curr_y] = 1;
    while (count < 200) {
        int x = curr_x + dir[k][0];
        int y = curr_y + dir[k][1];
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[x][y] == 0 && path[x][y] == 0) {
            curr_x = x;
            curr_y = y;
            path[x][y] = 1;
            count++;
        } else {
            k = (k + 1) % 4;
        }
    }
}

void print_path() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (path[i][j] == 1) {
                printf("# ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    create_maze();
    print_maze();
    find_path();
    print_path();
    return 0;
}
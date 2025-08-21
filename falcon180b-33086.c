//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 20

typedef struct {
    int x;
    int y;
} Point;

void init_array(int arr[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            arr[i][j] = 0;
        }
    }
}

void print_array(int arr[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

bool check_bounds(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void generate_maze(int arr[SIZE][SIZE]) {
    Point start = {0, 0};
    Point end = {SIZE - 1, SIZE - 1};
    Point current = start;
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

    srand(time(NULL));
    int count = 0;
    while (count < SIZE * SIZE / 2) {
        int dir = rand() % 4;
        Point next = {current.x + directions[dir][0], current.y + directions[dir][1]};

        if (check_bounds(next.x, next.y) && arr[next.x][next.y] == 0) {
            arr[current.x][current.y] = 1;
            arr[next.x][next.y] = 1;
            current = next;
            count++;
        }
    }

    arr[start.x][start.y] = 2;
    arr[end.x][end.y] = 3;
}

int main() {
    int maze[SIZE][SIZE];
    init_array(maze);
    generate_maze(maze);
    print_array(maze);

    return 0;
}
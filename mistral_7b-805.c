//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int x, y;
} point;

bool grid[SIZE][SIZE];
point stack[SIZE * SIZE];
int top = 0;

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(grid[i][j] ? "##" : " . ");
        }
        printf("\n");
    }
}

bool is_valid_move(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void visit(int x, int y) {
    grid[x][y] = true;
    stack[top++] = (point){x, y};

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx, ny = y + dy;

            if (is_valid_move(nx, ny) && !grid[nx][ny]) {
                visit(nx, ny);
            }
        }
    }
}

bool is_connected(int x, int y) {
    if (!is_valid_move(x, y)) {
        return false;
    }

    bool connected = false;
    stack[0] = (point){x, y};
    top = 1;

    while (top > 0) {
        int cx = stack[top - 1].x, cy = stack[top - 1].y;

        if (grid[cx][cy]) {
            visit(cx, cy);
            connected = true;
            break;
        }

        top--;
    }

    return connected;
}

void init_grid() {
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

int main() {
    init_grid();
    print_grid();

    bool percolation = false;

    for (int i = 0; i < SIZE; i++) {
        if (is_connected(i, 0)) {
            percolation = true;
            break;
        }
    }

    if (percolation) {
        printf("Percolation connection detected!\n");
    } else {
        printf("No percolation connection.\n");
    }

    return 0;
}
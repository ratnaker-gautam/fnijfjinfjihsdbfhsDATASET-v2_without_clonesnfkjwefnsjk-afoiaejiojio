//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_ITERATIONS 1000

int board[MAX_SIZE][MAX_SIZE];
int num_iterations = 0;
int num_dropped_balls = 0;
int num_filled_cells = 0;

void init_board() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void drop_ball() {
    int x = rand() % MAX_SIZE;
    int y = rand() % MAX_SIZE;
    if (board[y][x] == 0) {
        board[y][x] = 1;
        num_dropped_balls++;
        num_filled_cells++;
    }
}

void check_neighbors(int x, int y) {
    if (x > 0 && board[y][x-1] == 1) {
        board[y][x] = 1;
        num_filled_cells++;
    }
    if (x < MAX_SIZE-1 && board[y][x+1] == 1) {
        board[y][x] = 1;
        num_filled_cells++;
    }
    if (y > 0 && board[y-1][x] == 1) {
        board[y][x] = 1;
        num_filled_cells++;
    }
    if (y < MAX_SIZE-1 && board[y+1][x] == 1) {
        board[y][x] = 1;
        num_filled_cells++;
    }
}

void percolation_simulation() {
    srand(time(NULL));
    init_board();
    for (int i = 0; i < MAX_SIZE * MAX_SIZE; i++) {
        drop_ball();
    }
    while (num_filled_cells < MAX_SIZE * MAX_SIZE) {
        for (int i = 0; i < MAX_SIZE; i++) {
            for (int j = 0; j < MAX_SIZE; j++) {
                if (board[i][j] == 1) {
                    check_neighbors(i, j);
                }
            }
        }
        num_iterations++;
    }
    printf("Number of iterations: %d\n", num_iterations);
    printf("Number of dropped balls: %d\n", num_dropped_balls);
    printf("Number of filled cells: %d\n", num_filled_cells);
}

int main() {
    percolation_simulation();
    return 0;
}
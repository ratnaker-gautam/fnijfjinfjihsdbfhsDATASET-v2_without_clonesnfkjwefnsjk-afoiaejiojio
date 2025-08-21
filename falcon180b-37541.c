//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

int board[SIZE][SIZE];
int num_filled;

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
    num_filled = 0;
}

void draw_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    if (x < 0 || y < 0 || x >= SIZE || y >= SIZE) {
        return 0;
    }
    return 1;
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (is_valid(x - 1, y) && board[x - 1][y] == 1) {
        count++;
    }
    if (is_valid(x + 1, y) && board[x + 1][y] == 1) {
        count++;
    }
    if (is_valid(x, y - 1) && board[x][y - 1] == 1) {
        count++;
    }
    if (is_valid(x, y + 1) && board[x][y + 1] == 1) {
        count++;
    }
    return count;
}

int percolate(int x, int y) {
    if (board[x][y] == 0) {
        board[x][y] = 1;
        num_filled++;
        if (count_neighbors(x, y) == 3) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    init_board();
    int x, y;
    while (num_filled < SIZE * SIZE - 2) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (percolate(x, y)) {
            draw_board();
        }
    }
    printf("Simulation complete!\n");
    return 0;
}
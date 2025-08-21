//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10
#define DROP_PROB 0.5
#define DROP_SIZE 10

int board[ROW][COL] = {0};
int rand_row, rand_col;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = 1;
        }
    }
}

void draw_board() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (board[i][j] == 1) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

int is_valid(int row, int col) {
    return row >= 0 && row < ROW && col >= 0 && col < COL;
}

void percolate(int row, int col) {
    if (!is_valid(row, col)) return;
    if (row == 0 || row == ROW - 1 || col == 0 || col == COL - 1) {
        board[row][col] = 0;
    } else if (board[row][col] == 1) {
        board[row][col] = 0;
        percolate(row - 1, col);
        percolate(row + 1, col);
        percolate(row, col - 1);
        percolate(row, col + 1);
    }
}

void simulate() {
    int drops = 0;
    while (drops < DROP_SIZE) {
        rand_row = rand() % ROW;
        rand_col = rand() % COL;
        if (board[rand_row][rand_col] == 1 && rand() % 100 < DROP_PROB * 100) {
            board[rand_row][rand_col] = 0;
            drops++;
        }
        printf("Dropping at (%d,%d)\n", rand_row, rand_col);
        draw_board();
        usleep(100000);
    }
}

int main() {
    init_board();
    printf("Initial board:\n");
    draw_board();
    simulate();
    printf("Final board:\n");
    draw_board();
    return 0;
}
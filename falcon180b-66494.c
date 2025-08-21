//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define NUM_MINES 10

typedef struct {
    int row;
    int col;
    int is_mine;
} Cell;

void generate_mines(Cell board[ROWS][COLS]) {
    srand(time(NULL));
    int count = 0;
    while (count < NUM_MINES) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (board[row][col].is_mine == 0) {
            board[row][col].is_mine = 1;
            count++;
        }
    }
}

void print_board(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].is_mine == 1) {
                printf("* ");
            } else {
                printf("%d ", board[i][j].is_mine);
            }
        }
        printf("\n");
    }
}

int main() {
    Cell board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
            board[i][j].is_mine = 0;
        }
    }
    generate_mines(board);
    print_board(board);
    return 0;
}
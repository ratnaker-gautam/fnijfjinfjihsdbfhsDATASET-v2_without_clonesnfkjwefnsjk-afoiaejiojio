//Falcon-180B DATASET v1.0 Category: Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define NUM_MINES 10
#define BOARD_SIZE (MAX_ROWS * MAX_COLS)

typedef struct {
    int row, col;
} Cell;

void init_board(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
        }
    }
}

void place_mines(Cell board[MAX_ROWS][MAX_COLS]) {
    int count = 0;
    while (count < NUM_MINES) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        if (board[row][col].row!= -1) {
            board[row][col].row = -1;
            count++;
        }
    }
}

void print_board(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (board[i][j].row == -1) {
                printf("* ");
            } else {
                printf("%d ", board[i][j].row);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Cell board[MAX_ROWS][MAX_COLS];
    init_board(board);
    place_mines(board);
    print_board(board);
    return 0;
}
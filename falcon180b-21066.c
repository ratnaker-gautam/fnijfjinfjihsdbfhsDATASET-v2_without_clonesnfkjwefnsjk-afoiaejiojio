//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define NUM_MINES 10

typedef struct {
    int row;
    int col;
} Cell;

void init_board(Cell board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
        }
    }
}

void place_mines(Cell board[MAX_ROWS][MAX_COLS]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_MINES; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        while (board[row][col].row!= -1) {
            row = rand() % MAX_ROWS;
            col = rand() % MAX_COLS;
        }
        board[row][col].row = -1;
    }
}

void print_board(Cell board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (board[i][j].row == -1) {
                printf("*");
            } else {
                printf("%d", board[i][j].row);
            }
            printf(" ");
        }
        printf("\n");
    }
}

int main() {
    Cell board[MAX_ROWS][MAX_COLS];
    init_board(board);
    place_mines(board);
    print_board(board);
    return 0;
}
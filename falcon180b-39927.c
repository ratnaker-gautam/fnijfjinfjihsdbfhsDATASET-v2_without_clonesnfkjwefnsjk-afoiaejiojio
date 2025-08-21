//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define NUM_MINE 10

typedef struct {
    int row;
    int col;
    char symbol;
} Cell;

void init_board(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
            board[i][j].symbol = '.';
        }
    }
}

void place_mines(Cell board[MAX_ROWS][MAX_COLS]) {
    int count = 0;
    while (count < NUM_MINE) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        if (board[row][col].symbol == '.') {
            board[row][col].symbol = '*';
            count++;
        }
    }
}

void print_board(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%c ", board[i][j].symbol);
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
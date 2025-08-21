//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define BOARD_SIZE (ROWS * COLS)

typedef struct {
    char symbol;
    int row;
    int col;
} cell_t;

cell_t board[BOARD_SIZE];
int turn = 1;

void print_board() {
    printf("  1 | 2 | 3\n");
    printf("  ---------\n");
    printf("  4 | 5 | 6\n");
    printf("  ---------\n");
    printf("  7 | 8 | 9\n");
    printf("  ---------\n");
    printf(" 10 | 11 | 12\n");
    printf("  ---------\n");
}

void place_cell(char symbol) {
    int row = (int)rand() % ROWS;
    int col = (int)rand() % COLS;

    if (board[row * COLS + col].symbol == 0) {
        board[row * COLS + col].symbol = symbol;
        print_board();
    } else {
        printf("Error: Cell already occupied.\n");
    }
}

void get_move() {
    char move[5];
    printf("Enter your move (row first, then col): ");
    fgets(move, 5, stdin);
    int row = atoi(move);
    int col = atoi(move + 2);

    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        place_cell(board[row * COLS + col].symbol);
    } else {
        printf("Invalid move. Try again.\n");
        get_move();
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].symbol = 0;
    }

    while (1) {
        print_board();
        get_move();
    }

    return 0;
}
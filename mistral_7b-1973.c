//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define ELEMENTS (ROWS * COLS)

typedef struct {
    int value;
    int is_flipped;
} cell_t;

cell_t board[ROWS][COLS];

void initialize_board() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j].value = i * COLS + j + 1;
            board[i][j].is_flipped = 0;
        }
    }
}

void print_board() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c%c", (i % 2 == 0 && j % 2 == 0) ? ' ' : '|', (j % 2 == 0) ? (board[i][j].is_flipped ? ' X' : ' ') : (board[i][j].value > 9 ? '+' : ' ') + board[i][j].value - 1);
        }
        printf("|\n");
    }
}

void flip_cell(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }

    if (!board[row][col].is_flipped) {
        board[row][col].is_flipped = 1;
    } else {
        printf("Error: Cell is already flipped!\n");
        return;
    }
}

int check_match(int row1, int col1, int row2, int col2) {
    if (row1 == row2 && col1 == col2) {
        board[row1][col1].is_flipped = 0;
        board[row2][col2].is_flipped = 0;
        return 1;
    }

    return 0;
}

int main() {
    int i, j, row1, col1, row2, col2;
    int moves = 0;

    srand(time(NULL));

    initialize_board();

    for (i = 0; i < ELEMENTS / 2; i++) {
        do {
            row1 = rand() % ROWS;
            col1 = rand() % COLS;
        } while (board[row1][col1].is_flipped);

        board[row1][col1].is_flipped = 1;

        do {
            row2 = rand() % ROWS;
            col2 = rand() % COLS;
        } while (row1 == row2 && col1 == col2 || board[row2][col2].is_flipped);

        board[row2][col2].is_flipped = 1;
        moves++;
    }

    print_board();

    while (moves < ELEMENTS) {
        printf("\nEnter the row and column of the cell you want to flip (row col): ");
        scanf("%d%d", &row1, &col1);

        flip_cell(row1, col1);

        printf("Enter the row and column of the next cell you want to check (row col): ");
        scanf("%d%d", &row2, &col2);

        flip_cell(row2, col2);

        if (check_match(row1, col1, row2, col2)) {
            printf("Match found!\n");
            moves++;
            print_board();
        } else {
            printf("No match found. Try again.\n");
        }
    }

    printf("\nCongratulations, you've matched all the pairs!");

    return 0;
}
//Falcon-180B DATASET v1.0 Category: Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define NUM_EMPTY_CELLS (ROWS * COLS)

enum {
    EMPTY = '0',
    X = 'X',
    O = 'O'
};

void print_board(char board[ROWS][COLS])
{
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char board[ROWS][COLS], int row, int col)
{
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS && board[row][col] == EMPTY) {
        return 1;
    }

    return 0;
}

int get_empty_cell_count(char board[ROWS][COLS])
{
    int count = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == EMPTY) {
                count++;
            }
        }
    }

    return count;
}

int main()
{
    char board[ROWS][COLS] = { { EMPTY, EMPTY, EMPTY }, { EMPTY, EMPTY, EMPTY }, { EMPTY, EMPTY, EMPTY } };
    int player = 1;
    int moves = 0;

    srand(time(NULL));

    while (get_empty_cell_count(board) > 0) {
        int row, col;

        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (!is_valid_move(board, row, col));

        if (player == 1) {
            board[row][col] = X;
            player = 2;
        } else {
            board[row][col] = O;
            player = 1;
        }

        moves++;

        if (moves % 2 == 0) {
            system("clear");
            print_board(board);
            printf("\nMoves: %d\n", moves);
        }
    }

    if (player == 1) {
        printf("\nPlayer 1 wins!\n");
    } else {
        printf("\nPlayer 2 wins!\n");
    }

    return 0;
}
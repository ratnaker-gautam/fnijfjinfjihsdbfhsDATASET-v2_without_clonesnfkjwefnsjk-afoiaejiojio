//Falcon-180B DATASET v1.0 Category: Table Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define BOARD_SIZE (ROWS * COLS)

#define EMPTY '.'
#define X 'X'
#define O 'O'

void draw_board(char board[BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            printf("%c ", board[i * COLS + j]);
        }
        printf("\n");
    }
}

int check_winner(char board[BOARD_SIZE]) {
    // Check rows
    for (int i = 0; i < ROWS; ++i) {
        if (board[i * COLS]!= EMPTY && board[i * COLS] == board[(i * COLS) + 1] && board[(i * COLS) + 1] == board[(i * COLS) + 2]) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < COLS; ++j) {
        if (board[j]!= EMPTY && board[j] == board[(j + COLS) % BOARD_SIZE] && board[(j + COLS) % BOARD_SIZE] == board[(j + 2 * COLS) % BOARD_SIZE]) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0]!= EMPTY && board[0] == board[4] && board[4] == board[8]) {
        return 1;
    }
    if (board[2]!= EMPTY && board[2] == board[4] && board[4] == board[6]) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    char board[BOARD_SIZE] = {EMPTY};
    int player = 1;

    while (1) {
        system("clear");
        draw_board(board);
        printf("\nPlayer %d's turn.\n", player);

        int row, col;
        if (player == 1) {
            row = rand() % ROWS;
            col = rand() % COLS;
        } else {
            do {
                printf("Enter row and column (e.g. '1 2'): ");
                scanf("%d %d", &row, &col);
            } while (row < 1 || row > ROWS || col < 1 || col > COLS || board[row * COLS + col]!= EMPTY);
        }

        board[row * COLS + col] = (player == 1)? X : O;

        if (check_winner(board)) {
            printf("\nPlayer %d wins!\n", player);
            break;
        }

        player = (player == 1)? 2 : 1;
    }

    return 0;
}
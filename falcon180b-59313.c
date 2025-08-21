//Falcon-180B DATASET v1.0 Category: Table Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE 2

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY)
                printf("- ");
            else if (board[i][j] == BLACK)
                printf("X ");
            else
                printf("O ");
        }
        printf("\n");
    }
}

int is_valid_move(int board[BOARD_SIZE][BOARD_SIZE], int row, int col) {
    return (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == EMPTY);
}

int count_score(int board[BOARD_SIZE][BOARD_SIZE]) {
    int black_score = 0;
    int white_score = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK)
                black_score++;
            else if (board[i][j] == WHITE)
                white_score++;
        }
    }

    return black_score - white_score;
}

int main() {
    srand(time(0));

    int board[BOARD_SIZE][BOARD_SIZE] = {0};
    int current_player = BLACK;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    int row, col;
    while (1) {
        printf("Current score: %d\n", count_score(board));
        printf("Player %d's turn\n", current_player + 1);
        print_board(board);

        scanf("%d %d", &row, &col);
        if (!is_valid_move(board, row, col)) {
            printf("Invalid move\n");
            continue;
        }

        if (board[row][col] == EMPTY) {
            board[row][col] = current_player;
            if (count_score(board) == 0) {
                printf("Player %d wins!\n", current_player + 1);
                break;
            } else if (count_score(board) < 0) {
                current_player = WHITE;
            }
        } else {
            printf("Cell already occupied\n");
        }
    }

    return 0;
}
//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define NUM_PLAYERS 2
#define X 1
#define O 2
#define EMPTY 0

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == X) {
                printf("X ");
            } else if (board[i][j] == O) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int check_winner(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        } else if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    } else if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }
    return EMPTY;
}

int main() {
    srand(time(NULL));
    int board[BOARD_SIZE][BOARD_SIZE] = {0};
    int player = X;
    int moves = 0;
    while (moves < BOARD_SIZE * BOARD_SIZE) {
        print_board(board);
        int row, col;
        if (player == X) {
            row = rand() % BOARD_SIZE;
            col = rand() % BOARD_SIZE;
        } else {
            int empty_row, empty_col;
            while (1) {
                empty_row = rand() % BOARD_SIZE;
                empty_col = rand() % BOARD_SIZE;
                if (board[empty_row][empty_col] == EMPTY) {
                    break;
                }
            }
            row = empty_row;
            col = empty_col;
        }
        if (board[row][col] == EMPTY) {
            board[row][col] = player;
            moves++;
            if (check_winner(board) == player) {
                printf("Player %d wins!\n", player);
                break;
            } else if (moves == BOARD_SIZE * BOARD_SIZE - 1) {
                printf("It's a draw.\n");
                break;
            }
            player = (player == X)? O : X;
        }
    }
    return 0;
}
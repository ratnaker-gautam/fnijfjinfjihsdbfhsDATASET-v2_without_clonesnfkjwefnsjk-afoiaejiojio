//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
/*
 * C Tic Tac Toe AI example program in an automated style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY 0
#define PLAYER_X 1
#define PLAYER_O 2

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case PLAYER_X:
                    printf("X");
                    break;
                case PLAYER_O:
                    printf("O");
                    break;
            }
            if (j == BOARD_SIZE - 1) {
                printf("\n");
            }
        }
    }
}

int check_win(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void make_move(int board[BOARD_SIZE][BOARD_SIZE], int player, int row, int col) {
    board[row][col] = player;
}

void make_random_move(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    int row = rand() % BOARD_SIZE;
    int col = rand() % BOARD_SIZE;
    make_move(board, player, row, col);
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };

    int player = PLAYER_X;
    int move_count = 0;

    while (1) {
        print_board(board);

        if (check_win(board)) {
            printf("Game over! The winner is player %d\n", player);
            break;
        }

        if (move_count % 2 == 0) {
            make_random_move(board, player);
            player = PLAYER_O;
        } else {
            make_random_move(board, player);
            player = PLAYER_X;
        }

        move_count++;
    }

    return 0;
}
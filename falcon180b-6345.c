//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY '-'
#define X_PLAYER 'X'
#define O_PLAYER 'O'

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i;

    // Check rows
    for(i = 0; i < BOARD_SIZE; i++) {
        if(board[i][0]!= EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // Check columns
    for(i = 0; i < BOARD_SIZE; i++) {
        if(board[0][i]!= EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }

    // Check diagonals
    if(board[0][0]!= EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if(board[0][2]!= EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int check_tie(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            if(board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void tic_tac_toe(char board[BOARD_SIZE][BOARD_SIZE], int player) {
    int i, j;
    int valid_move = 0;

    while(!valid_move) {
        srand(time(NULL));
        i = rand() % BOARD_SIZE;
        j = rand() % BOARD_SIZE;

        if(board[i][j] == EMPTY) {
            valid_move = 1;
            board[i][j] = (player == 1)? X_PLAYER : O_PLAYER;
        }
    }

    if(check_winner(board)) {
        printf("Player %d wins!\n", player);
        exit(0);
    } else if(check_tie(board)) {
        printf("Tie game!\n");
        exit(0);
    }

    if(player == 1) {
        player++;
    } else {
        player--;
    }

    tic_tac_toe(board, player);
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}};
    int player = 1;

    tic_tac_toe(board, player);

    return 0;
}
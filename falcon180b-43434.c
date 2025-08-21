//Falcon-180B DATASET v1.0 Category: Table Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define MAX_MOVES 9
#define EMPTY 0
#define X 1
#define O 2
#define PLAYER_X 1
#define PLAYER_O 2
#define WINNER 3

void init_board(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return i + 1;
        }
    }
    for (int j = 0; j < COLS; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return j + 1;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return WINNER;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return WINNER;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    init_board(board);
    int player = PLAYER_X;
    int moves = 0;
    while (moves < MAX_MOVES) {
        print_board(board);
        int row, col;
        while (1) {
            row = rand() % ROWS;
            col = rand() % COLS;
            if (board[row][col] == EMPTY) {
                break;
            }
        }
        board[row][col] = player == PLAYER_X? X : O;
        moves++;
        if (check_winner(board) == player) {
            printf("Player %d wins!\n", player);
            break;
        }
        player = player == PLAYER_X? PLAYER_O : PLAYER_X;
    }
    return 0;
}
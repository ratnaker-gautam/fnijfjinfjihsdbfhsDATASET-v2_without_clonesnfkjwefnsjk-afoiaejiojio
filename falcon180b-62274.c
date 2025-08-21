//Falcon-180B DATASET v1.0 Category: Table Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define EMPTY 0
#define X 1
#define O 2
#define PLAYER_X 1
#define PLAYER_O 2
#define MAX_MOVES 9

void draw_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner(int board[ROWS][COLS]) {
    int i;

    // Check rows
    for (i = 0; i < ROWS; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (i = 0; i < COLS; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return EMPTY;
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS] = { {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY} };
    int player = PLAYER_X;
    int move_count = 0;

    while (move_count < MAX_MOVES) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (board[x][y]!= EMPTY);

        board[x][y] = player == PLAYER_X? X : O;
        player = player == PLAYER_X? PLAYER_O : PLAYER_X;
        move_count++;

        if (check_winner(board)!= EMPTY) {
            printf("Player %d wins!\n", (player == PLAYER_X? 1 : 2));
            break;
        }
    }

    draw_board(board);

    return 0;
}
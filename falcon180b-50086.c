//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BALLS 75

typedef struct {
    int row;
    int col;
} Ball;

void print_board(Ball board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].row!= -1 && board[i][j].col!= -1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Ball board[ROWS][COLS];
    int num_balls_placed = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].row = -1;
            board[i][j].col = -1;
        }
    }

    int ball_row, ball_col;
    for (int i = 0; i < NUM_BALLS; i++) {
        do {
            ball_row = rand() % ROWS;
            ball_col = rand() % COLS;
        } while (board[ball_row][ball_col].row!= -1 && board[ball_row][ball_col].col!= -1);

        board[ball_row][ball_col].row = ball_row;
        board[ball_row][ball_col].col = ball_col;
        num_balls_placed++;
    }

    int player_row, player_col;
    do {
        printf("Enter your row: ");
        scanf("%d", &player_row);
        printf("Enter your column: ");
        scanf("%d", &player_col);
    } while (player_row < 0 || player_row >= ROWS || player_col < 0 || player_col >= COLS);

    board[player_row][player_col].row = player_row;
    board[player_row][player_col].col = player_col;

    int win = 0;
    while (!win) {
        print_board(board);

        int input;
        printf("Press any key to continue...\n");
        scanf("%d", &input);

        win = check_win(board, player_row, player_col);
    }

    return 0;
}

int check_win(Ball board[ROWS][COLS], int player_row, int player_col) {
    int win = 0;

    // Check rows
    for (int i = 0; i < ROWS; i++) {
        if (board[i][player_col].row == player_row && board[i][player_col].col == player_col) {
            win = 1;
            break;
        }
    }

    // Check columns
    for (int j = 0; j < COLS; j++) {
        if (board[player_row][j].row == player_row && board[player_row][j].col == player_col) {
            win = 1;
            break;
        }
    }

    // Check diagonals
    if (board[player_row][player_col].row == player_row && board[player_row][player_col].col == player_col) {
        win = 1;
    }

    return win;
}
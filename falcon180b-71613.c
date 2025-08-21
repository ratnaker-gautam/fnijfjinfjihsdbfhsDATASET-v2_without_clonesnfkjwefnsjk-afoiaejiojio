//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

int board[SIZE][SIZE];

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void move(int row, int col, int player) {
    int i, j, dir;
    if (player == 1) {
        dir = 1;
    } else {
        dir = -1;
    }
    for (i = row, j = col; i >= 0 && i < SIZE && j >= 0 && j < SIZE; i += dir, j += dir) {
        if (board[i][j] == 0) {
            board[i][j] = player;
            return;
        } else if (board[i][j] == player) {
            return;
        } else {
            break;
        }
    }
}

int check_win(int player) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == player) {
            return 1;
        }
    }
    for (j = 0; j < SIZE; j++) {
        if (board[0][j] == player) {
            return 1;
        }
    }
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE - 1; j++) {
            if (board[i][j] == player && board[i][j + 1] == player) {
                return 1;
            }
        }
    }
    for (i = 0; i < SIZE - 1; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == player && board[i + 1][j] == player) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    init_board();
    int player = 1;
    while (1) {
        print_board();
        int row, col;
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == 0) {
            move(row, col, player);
            if (check_win(player)) {
                printf("Player %d wins!\n", player);
                break;
            }
            player =!player;
        } else {
            printf("Invalid move!\n");
        }
    }
    return 0;
}
//Falcon-180B DATASET v1.0 Category: Educational ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void init_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void print_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE - 2; i++) {
        if (board[i][0] == board[i + 1][0] && board[i + 1][0] == board[i + 2][0]) {
            return 1;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    init_board(board);
    int player = 1;
    while (1) {
        int x, y;
        printf("Player %d's turn.\n", player);
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
            printf("Invalid move.\n");
            continue;
        }
        if (board[x][y]!= '.') {
            printf("Invalid move.\n");
            continue;
        }
        board[x][y] = (player == 1)? 'X' : 'O';
        if (check_win(board)) {
            printf("Player %d wins!\n", player);
            break;
        }
        player = (player == 1)? 2 : 1;
    }
    return 0;
}
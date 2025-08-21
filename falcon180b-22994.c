//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'X') {
                printf("X ");
            } else if (board[i][j] == 'O') {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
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

int check_draw(char board[BOARD_SIZE][BOARD_SIZE]) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == '_') {
                count++;
            }
        }
    }
    return count == 0;
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE] = { {'_', '_', '_'}, {'_', '_', '_'}, {'_', '_', '_'} };
    int player = 1;
    int moves = 0;

    while (!check_win(board) &&!check_draw(board)) {
        print_board(board);
        int x, y;
        if (player == 1) {
            printf("Player 1's turn. Enter your move: ");
            scanf("%d%d", &x, &y);
            x--;
            y--;
            if (board[x][y] == '_') {
                board[x][y] = 'X';
                player = 2;
                moves++;
            } else {
                printf("Invalid move.\n");
            }
        } else {
            printf("Player 2's turn. Enter your move: ");
            scanf("%d%d", &x, &y);
            x--;
            y--;
            if (board[x][y] == '_') {
                board[x][y] = 'O';
                player = 1;
                moves++;
            } else {
                printf("Invalid move.\n");
            }
        }
    }

    if (check_win(board)) {
        printf("Player %d wins!\n", player);
    } else {
        printf("Draw.\n");
    }

    return 0;
}
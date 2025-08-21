//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int row;
    int col;
} Coordinates;

void printBoard(int board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void playerMove(int board[3][3], int player) {
    printf("Player %d's turn\n", player + 1);
    int row, col;
    bool validMove = false;

    while (!validMove) {
        printf("Enter row (1-3): ");
        scanf("%d", &row);
        if (row < 1 || row > 3) {
            printf("Invalid row. Try again.\n");
        } else {
            validMove = true;
        }

        printf("Enter column (1-3): ");
        scanf("%d", &col);
        if (col < 1 || col > 3) {
            printf("Invalid column. Try again.\n");
        } else {
            validMove = true;
        }

        if (board[row - 1][col - 1] == 0) {
            board[row - 1][col - 1] = player;
            validMove = true;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int isWinner(int board[3][3], int player) {
    int winner = 0;

    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player) {
        winner = 1;
    } else if (board[0][2] == board[1][1] && board[0][2] == board[2][0] && board[0][2] == player) {
        winner = 1;
    } else if (board[1][0] == board[2][1] && board[1][0] == board[0][2] && board[1][0] == player) {
        winner = 1;
    } else if (board[2][0] == board[1][1] && board[2][0] == board[0][2] && board[2][0] == player) {
        winner = 1;
    } else if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0]!= player) {
        winner = 2;
    } else if (board[0][2] == board[1][1] && board[0][2] == board[2][0] && board[0][2]!= player) {
        winner = 2;
    } else if (board[1][0] == board[2][1] && board[1][0] == board[0][2] && board[1][0]!= player) {
        winner = 2;
    } else if (board[2][0] == board[1][1] && board[2][0] == board[0][2] && board[2][0]!= player) {
        winner = 2;
    }

    return winner;
}

int main() {
    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

    printf("Welcome to Tic Tac Toe!\n");

    while (true) {
        printBoard(board);
        if (isWinner(board, 1)) {
            printf("Player 1 wins!\n");
            break;
        } else if (isWinner(board, 2)) {
            printf("Player 2 wins!\n");
            break;
        }

        playerMove(board, 1);
        playerMove(board, 2);
    }

    return 0;
}
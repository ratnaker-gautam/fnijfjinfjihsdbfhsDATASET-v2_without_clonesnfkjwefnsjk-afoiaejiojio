//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: safe
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// Define the game board as a 3x3 array
int board[3][3] = {
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0}
};

bool isSpaceFree(int x, int y) {
    return board[x][y] == 0;
}

void printBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

bool isGameOver() {
    for (int i = 0; i < 3; i++) {
        if (isSpaceFree(i, 0) && isSpaceFree(i, 1) && isSpaceFree(i, 2)) {
            return false;
        }
    }

    for (int j = 0; j < 3; j++) {
        if (isSpaceFree(0, j) && isSpaceFree(1, j) && isSpaceFree(2, j)) {
            return false;
        }
    }

    if (board[0][0]!= 0 && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return true;
    }
    if (board[0][1]!= 0 && board[0][1] == board[1][2] && board[1][2] == board[2][0]) {
        return true;
    }
    if (board[0][2]!= 0 && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return true;
    }
    if (board[1][0]!= 0 && board[1][0] == board[2][1] && board[2][1] == board[0][2]) {
        return true;
    }
    if (board[1][1]!= 0 && board[1][1] == board[2][2] && board[2][2] == board[0][1]) {
        return true;
    }
    if (board[1][2]!= 0 && board[1][2] == board[2][0] && board[2][0] == board[0][1]) {
        return true;
    }
    if (board[2][0]!= 0 && board[2][0] == board[1][1] && board[1][1] == board[0][2]) {
        return true;
    }
    if (board[2][1]!= 0 && board[2][1] == board[1][2] && board[1][2] == board[0][0]) {
        return true;
    }
    if (board[2][2]!= 0 && board[2][2] == board[1][1] && board[1][1] == board[0][0]) {
        return true;
    }

    return true;
}

int main() {
    while (!isGameOver()) {
        printBoard();
        int moveX, moveY;
        printf("Player 1: Please enter your move (0-2, 0-2): ");
        scanf("%d %d", &moveX, &moveY);
        if (isSpaceFree(moveX, moveY)) {
            board[moveX][moveY] = 1;
        } else {
            printf("Invalid move, please try again.\n");
        }
    }

    printf("Game Over! Player 1 wins!\n");

    return 0;
}
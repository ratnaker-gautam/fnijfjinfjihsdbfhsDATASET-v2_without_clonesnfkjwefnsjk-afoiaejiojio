//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLAYER_1 1
#define PLAYER_2 2
#define BLACK 1
#define WHITE 2
#define BOARD_SIZE 8

// Function to print the board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    printf("    1  2  3  4  5  6  7  8\n");
    printf("  -----+-----+-----+-----+-----+-----+-----+-----+\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK)
                printf(" %c ", 'B');
            else if (board[i][j] == WHITE)
                printf(" %c ", 'W');
            else
                printf("   ");
            if ((j + 1) % 2 == 0 && j + 1 < BOARD_SIZE)
                printf(" | ");
        }
        if (i + 1 < BOARD_SIZE)
            printf("-------+-------+-------+-------+-------+-------+-------+--------\n");
        else
            printf("-------+-------+-------+-------+-------+\n");
    }
}

// Function to check if a move is legal
int isMoveLegal(int board[BOARD_SIZE][BOARD_SIZE], int moveRow, int moveCol) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == WHITE) {
                if (moveRow == i && moveCol == j)
                    return 1;
                else if (moveRow == i + 1 && moveCol == j + 1)
                    return 1;
                else if (moveRow == i + 1 && moveCol == j - 1)
                    return 1;
                else if (moveRow == i - 1 && moveCol == j - 1)
                    return 1;
                else if (moveRow == i - 1 && moveCol == j + 1)
                    return 1;
                else if (moveRow == i + 1 && moveCol == j - 1)
                    return 1;
            }
        }
    }
    return 0;
}

// Function to check if a player has won the game
int isGameOver(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == WHITE && (board[i][j] == board[i + 1][j] && board[i + 1][j] == board[i + 2][j]))
                return 1;
            else if (board[i][j] == BLACK && (board[i][j] == board[i + 1][j] && board[i + 1][j] == board[i + 2][j]))
                return 1;
        }
    }
    return 0;
}

// Function to simulate the game
void simulateGame() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int player, moveRow, moveCol;
    int gameOver = 0;
    int moveCounter = 0;

    while (!gameOver) {
        printBoard(board);
        printf("Player %d's turn.\n", player);
        scanf("%d %d", &moveRow, &moveCol);
        if (!isMoveLegal(board, moveRow, moveCol)) {
            printf("Invalid move. Please try again.\n");
            continue;
        }
        board[moveRow][moveCol] = player;
        if (isGameOver(board)) {
            if (player == PLAYER_1)
                printf("Player 1 wins!\n");
            else
                printf("Player 2 wins!\n");
            gameOver = 1;
        }
        if (++moveCounter % 2 == 0)
            player = (player + 1) % 2;
    }
}

int main() {
    simulateGame();
    return 0;
}
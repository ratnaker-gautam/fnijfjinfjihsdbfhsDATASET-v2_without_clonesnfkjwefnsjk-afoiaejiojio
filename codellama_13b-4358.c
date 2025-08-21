//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: innovative
// Tic Tac Toe AI in an innovative style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TURNS 9
#define BOARD_SIZE 3
#define TIC 1
#define TAC 2
#define TOE 3

// Function to print the tic tac toe board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  1 | 2 | 3\n");
    printf("  ---------\n");
    printf(" 1 | %c | %c | %c\n", board[0][0], board[0][1], board[0][2]);
    printf("  ---------\n");
    printf(" 2 | %c | %c | %c\n", board[1][0], board[1][1], board[1][2]);
    printf("  ---------\n");
    printf(" 3 | %c | %c | %c\n", board[2][0], board[2][1], board[2][2]);
    printf("  ---------\n");
}

// Function to check if a player has won the game
int checkWin(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

// Function to check if the game is a draw
int checkDraw(int board[BOARD_SIZE][BOARD_SIZE]) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != 0) {
                count++;
            }
        }
    }
    return (count == BOARD_SIZE * BOARD_SIZE);
}

// Function to make a move
int makeMove(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    int row, col;
    do {
        printf("Enter row and column (1-3): ");
        scanf("%d %d", &row, &col);
        row--;
        col--;
    } while (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != 0);
    board[row][col] = player;
}

// Function to get the next player
int getNextPlayer(int player) {
    return (player == TIC) ? TAC : TOE;
}

// Function to play a game of tic tac toe
void playGame(int board[BOARD_SIZE][BOARD_SIZE]) {
    int player = TIC;
    int count = 0;
    while (count < MAX_TURNS && !checkWin(board, player) && !checkDraw(board)) {
        printBoard(board);
        makeMove(board, player);
        player = getNextPlayer(player);
        count++;
    }
    printBoard(board);
    if (checkWin(board, player)) {
        printf("Player %c wins!\n", player);
    } else if (checkDraw(board)) {
        printf("It's a draw!\n");
    }
}

// Function to play multiple games of tic tac toe
void playMultipleGames(int n) {
    int board[BOARD_SIZE][BOARD_SIZE] = {0};
    for (int i = 0; i < n; i++) {
        playGame(board);
    }
}

int main() {
    srand(time(0));
    playMultipleGames(10);
    return 0;
}
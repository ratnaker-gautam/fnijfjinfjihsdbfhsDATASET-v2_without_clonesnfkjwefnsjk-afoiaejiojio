//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 0
#define BLACK 1

// Function to print the board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
bool isValidMove(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int player) {
    // Check if the move is within the board
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return false;
    }

    // Check if the move is empty
    if (board[row][col]!= 0) {
        return false;
    }

    // Check if the move is legal
    if (row == 0 && col == 0) {
        if (player == WHITE && board[row][col] == WHITE) {
            return false;
        }
        else if (player == BLACK && board[row][col] == BLACK) {
            return false;
        }
        else {
            return true;
        }
    }
    else if (row == 0 && col == 7) {
        if (player == WHITE && board[row][col] == WHITE) {
            return false;
        }
        else if (player == BLACK && board[row][col] == BLACK) {
            return false;
        }
        else {
            return true;
        }
    }
    else if (row == 7 && col == 0) {
        if (player == WHITE && board[row][col] == WHITE) {
            return false;
        }
        else if (player == BLACK && board[row][col] == BLACK) {
            return false;
        }
        else {
            return true;
        }
    }
    else if (row == 7 && col == 7) {
        if (player == WHITE && board[row][col] == WHITE) {
            return false;
        }
        else if (player == BLACK && board[row][col] == BLACK) {
            return false;
        }
        else {
            return true;
        }
    }
    else if (row == 0 || row == 7 || col == 0 || col == 7) {
        if (player == WHITE && board[row][col] == WHITE) {
            return false;
        }
        else if (player == BLACK && board[row][col] == BLACK) {
            return false;
        }
        else {
            return true;
        }
    }
    else if (board[row][col] == player) {
        return false;
    }
    else {
        return true;
    }
}

// Function to check if the game is over
bool isGameOver(int board[BOARD_SIZE][BOARD_SIZE]) {
    // Check if there are any moves left
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}

// Function to check if a player has won
bool isPlayerWinner(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    // Check if all pieces are of the same color
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j]!= player && board[i][j]!= 0) {
                return false;
            }
        }
    }
    return true;
}

// Function to switch the player
void switchPlayer(int player) {
    player = player == WHITE? BLACK : WHITE;
}

// Function to make a move
void makeMove(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int player) {
    if (isValidMove(board, row, col, player)) {
        board[row][col] = player;
        printf("Player %d moved from (%d, %d) to (%d, %d)\n", player, row, col, row, col);
    }
}

// Function to check if the game is a draw
bool isDraw(int board[BOARD_SIZE][BOARD_SIZE]) {
    // Check if there are no moves left
    if (isGameOver(board)) {
        return true;
    }

    // Check if the board is full
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}

// Main function
int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Set the starting player
    int player = WHITE;

    // Print the initial board
    printf("Initial board:\n");
    printBoard(board);

    // Loop until the game is over
    while (!isGameOver(board)) {
        // Check if the game is a draw
        if (isDraw(board)) {
            printf("The game is a draw!\n");
            break;
        }

        // Print the board
        printf("Current board:\n");
        printBoard(board);

        // Get the player's move
        int row, col;
        printf("Player %d, please enter the row and column of the piece you want to move: ", player);
        scanf("%d %d", &row, &col);

        // Make the move
        makeMove(board, row, col, player);

        // Switch the player
        switchPlayer(player);

        // Print the board after the move
        printf("After the move:\n");
        printBoard(board);
    }

    // Check if the game is over
    if (isGameOver(board)) {
        printf("Player %d wins!\n", player == WHITE? 1 : 2);
    }
    else {
        printf("The game is a draw!\n");
    }

    return 0;
}
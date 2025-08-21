//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2

// Define the game board
int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
    {0, 0, 0},
    {0, 0, 0}};

// Define the game state
enum GameState { PLAYER_X_WON, PLAYER_O_WON, DRAW, NOT_WON };

// Function to place a piece on the board
void placePiece(int x, int y, int player) {
    if (board[x][y] == 0) {
        board[x][y] = player;
    }
}

// Function to check if a player has won
int hasWon(int player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[j][0] == player && board[j][1] == player && board[j][2] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }

    // If all else fails, it's a draw
    return 0;
}

// Function to generate the next move
int nextMove() {
    // Randomly select a move
    int x = rand() % BOARD_SIZE;
    int y = rand() % BOARD_SIZE;

    // If the move is valid, return it
    if (board[x][y] == 0) {
        return x * BOARD_SIZE + y;
    } else {
        // If the move is not valid, try again
        return nextMove();
    }
}

int main() {
    // Initialize the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Set up the game state
    enum GameState state = NOT_WON;

    // Loop until the game is won or drawn
    while (state != PLAYER_X_WON && state != PLAYER_O_WON && state != DRAW) {
        // Get the next move
        int move = nextMove();

        // Place the piece
        placePiece(move / BOARD_SIZE, move % BOARD_SIZE, PLAYER_O);

        // Check if the player has won
        state = hasWon(PLAYER_O);

        // If the player has won, they are the winner
        if (state == PLAYER_X_WON) {
            printf("Player X has won!\n");
        }
    }

    // If the game is drawn, it's a draw
    if (state == DRAW) {
        printf("It's a draw!\n");
    }

    return 0;
}
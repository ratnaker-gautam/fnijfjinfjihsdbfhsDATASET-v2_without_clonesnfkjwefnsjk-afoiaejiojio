//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: single-threaded
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE 0
#define PLAYER_X 1
#define PLAYER_O 2

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE] = {
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}
};

// Function to place a piece on the board
void placePiece(int x, int y, int player) {
    if (board[x][y] == EMPTY_SPACE) {
        board[x][y] = player;
    }
}

// Function to check if the player has won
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

    // If all moves have been made and there is no winner, it's a draw
    return 0;
}

// Function to generate the next move
int nextMove() {
    // Randomly select a move
    int move = rand() % 9;

    // If the move is invalid, generate a new move
    while (board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY_SPACE) {
        move = rand() % 9;
    }

    return move;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game until one player wins or there is a draw
    int gameWon = 0;
    while (!gameWon) {
        // Get the next move
        int move = nextMove();

        // Place the piece on the board
        placePiece(move / BOARD_SIZE, move % BOARD_SIZE, PLAYER_O);

        // Check if the player has won
        gameWon = hasWon(PLAYER_O);

        // If the player has won, they win the game
        if (gameWon) {
            printf("Player O has won!");
        }
    }

    // If there is no winner, it's a draw
    printf("It's a draw!");

    return 0;
}
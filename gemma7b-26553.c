//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define a structure to represent the game board
typedef struct GameBoard {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
    int gameWon;
} GameBoard;

// Function to initialize the game board
void initializeGameBoard(GameBoard *board) {
    board->currentPlayer = PLAYER_X;
    board->gameWon = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j] = ' ';
        }
    }
}

// Function to place a piece on the board
void placePiece(GameBoard *board, int x, int y) {
    if (board->board[x][y] != ' ') {
        return;
    }
    board->board[x][y] = board->currentPlayer;
}

// Function to check if the player has won
int hasWon(GameBoard *board, char player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[0][i] == player && board->board[1][i] == player && board->board[2][i] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board->board[j][0] == player && board->board[j][1] == player && board->board[j][2] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board->board[0][0] == player && board->board[1][1] == player && board->board[2][2] == player) {
        return 1;
    }

    // If all else fails, it's a draw
    return 0;
}

// Function to play the game
void playGame(GameBoard *board) {
    int move = 0;
    while (!board->gameWon) {
        // Get the player's move
        move = getRandomMove(board);

        // Place the piece on the board
        placePiece(board, move / BOARD_SIZE, move % BOARD_SIZE);

        // Check if the player has won
        if (hasWon(board, board->currentPlayer)) {
            board->gameWon = 1;
        }
    }
}

// Function to get a random move
int getRandomMove(GameBoard *board) {
    int move = rand() % (BOARD_SIZE * BOARD_SIZE);
    while (board->board[move / BOARD_SIZE][move % BOARD_SIZE] != ' ') {
        move = rand() % (BOARD_SIZE * BOARD_SIZE);
    }
    return move;
}

int main() {
    GameBoard board;
    initializeGameBoard(&board);
    playGame(&board);

    return 0;
}
//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SLOT 0
#define PLAYER_X 1
#define PLAYER_O 2

// Define the board structure
typedef struct Board {
    int board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
    int gameStatus;
} Board;

// Function to initialize the board
void initializeBoard(Board *board) {
    board->currentPlayer = PLAYER_X;
    board->gameStatus = EMPTY_SLOT;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j] = EMPTY_SLOT;
        }
    }
}

// Function to place a mark on the board
void placeMark(Board *board, int row, int column) {
    if (board->board[row][column] != EMPTY_SLOT) {
        return;
    }
    board->board[row][column] = board->currentPlayer;
}

// Function to check if the player has won
int hasWon(Board *board, int player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[i][0] == player && board->board[i][1] == player && board->board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board->board[0][j] == player && board->board[1][j] == player && board->board[2][j] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board->board[0][0] == player && board->board[1][1] == player && board->board[2][2] == player) {
        return 1;
    }

    // If all slots are filled and no one has won, it's a draw
    return 2;
}

// Function to play the game
void playGame(Board *board) {
    int gameLoop = 1;
    while (gameLoop) {
        // Get the player's move
        int row = rand() % BOARD_SIZE;
        int column = rand() % BOARD_SIZE;

        // Place the mark on the board
        placeMark(board, row, column);

        // Check if the player has won or if it's a draw
        int winner = hasWon(board, board->currentPlayer);
        if (winner == 1) {
            printf("Player %d has won!", board->currentPlayer);
            gameLoop = 0;
        } else if (winner == 2) {
            printf("It's a draw!");
            gameLoop = 0;
        }

        // Switch to the next player
        board->currentPlayer = (board->currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
}

int main() {
    Board board;
    initializeBoard(&board);
    playGame(&board);

    return 0;
}
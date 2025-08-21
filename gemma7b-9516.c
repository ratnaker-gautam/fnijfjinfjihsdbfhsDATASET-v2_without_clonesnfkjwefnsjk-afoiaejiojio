//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define the tic tac toe board structure
typedef struct Board {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
    int moveCount;
} Board;

// Function to initialize the tic tac toe board
void initializeBoard(Board *board) {
    board->currentPlayer = PLAYER_X;
    board->moveCount = 0;
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board->board[r][c] = EMPTY_SPACE;
        }
    }
}

// Function to make a move on the tic tac toe board
void makeMove(Board *board, int row, int column) {
    if (board->board[row][column] != EMPTY_SPACE) {
        return;
    }

    board->board[row][column] = board->currentPlayer;
    board->moveCount++;
}

// Function to check if the player has won the game
int hasWon(Board *board) {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (board->board[r][0] == board->board[r][1] && board->board[r][0] == board->board[r][2] && board->board[r][0] == board->currentPlayer) {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (board->board[0][c] == board->board[1][c] && board->board[0][c] == board->board[2][c] && board->board[0][c] == board->currentPlayer) {
            return 1;
        }
    }

    // Check diagonals
    if (board->board[0][0] == board->board[1][1] && board->board[0][0] == board->board[2][2] && board->board[0][0] == board->currentPlayer) {
        return 1;
    }

    // If all moves have been made and there is no winner, it's a draw
    return 0;
}

// Function to play the tic tac toe game
void playTicTacToe(Board *board) {
    // Loop until someone has won or there is a draw
    while (!hasWon(board) && board->moveCount < BOARD_SIZE * BOARD_SIZE) {
        // Get the player's move
        int row = rand() % BOARD_SIZE;
        int column = rand() % BOARD_SIZE;

        // Make the move
        makeMove(board, row, column);
    }

    // Print the winner or draw message
    if (hasWon(board)) {
        printf("Congratulations, %c, you won!\n", board->currentPlayer);
    } else {
        printf("It's a draw!\n");
    }
}

int main() {
    Board board;
    initializeBoard(&board);
    playTicTacToe(&board);

    return 0;
}
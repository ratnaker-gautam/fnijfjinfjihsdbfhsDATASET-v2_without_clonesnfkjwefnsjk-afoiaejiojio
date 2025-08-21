//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BOARD_SIZE 3
#define EMPTY_SPOT -1
#define PLAYER_X 1
#define PLAYER_O 2

// Game board structure
typedef struct GameBoard {
    int board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
    int currentPlayer;
    int gameStatus;
} GameBoard;

// Function to initialize the game board
void initializeBoard(GameBoard *board) {
    board->currentPlayer = PLAYER_X;
    board->gameStatus = EMPTY_SPOT;
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            board->board[i][j] = EMPTY_SPOT;
        }
    }
}

// Function to place a piece on the board
void placePiece(GameBoard *board, int x, int y) {
    if (board->board[x][y] != EMPTY_SPOT) {
        return;
    }

    board->board[x][y] = board->currentPlayer;
}

// Function to check if the player has won
int hasWon(GameBoard *board, int player) {
    // Check rows
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        if (board->board[0][i] == player && board->board[1][i] == player && board->board[2][i] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < MAX_BOARD_SIZE; j++) {
        if (board->board[j][0] == player && board->board[j][1] == player && board->board[j][2] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board->board[0][0] == player && board->board[1][1] == player && board->board[2][2] == player) {
        return 1;
    }

    if (board->board[0][2] == player && board->board[1][1] == player && board->board[2][0] == player) {
        return 1;
    }

    return 0;
}

// Function to check if the board is full
int isBoardFull(GameBoard *board) {
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            if (board->board[i][j] == EMPTY_SPOT) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to play the game
void playGame(GameBoard *board) {
    int moveCount = 0;

    // Loop until someone wins or the board is full
    while (board->gameStatus == EMPTY_SPOT) {
        // Get the player's move
        int x = rand() % MAX_BOARD_SIZE;
        int y = rand() % MAX_BOARD_SIZE;

        // Place the piece on the board
        placePiece(board, x, y);

        // Check if the player has won
        if (hasWon(board, board->currentPlayer)) {
            board->gameStatus = board->currentPlayer;
        }

        // Increment the move count
        moveCount++;
    }

    // Print the game result
    if (board->gameStatus == PLAYER_X) {
        printf("Player X has won!");
    } else if (board->gameStatus == PLAYER_O) {
        printf("Player O has won!");
    } else {
        printf("It's a draw!");
    }

    // Print the game board
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            printf("%d ", board->board[i][j]);
        }

        printf("\n");
    }

    // Print the number of moves
    printf("Number of moves: %d", moveCount);
}

int main() {
    GameBoard board;
    initializeBoard(&board);
    playGame(&board);

    return 0;
}
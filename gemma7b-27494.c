//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define BOARD_SIZE 3

// Define the winning conditions
#define WIN_CONDITION_ROW 0
#define WIN_CONDITION_COL 1
#define WIN_CONDITION_DIAG 2

// Define the player's move
#define PLAYER_MOVE_X 0
#define PLAYER_MOVE_O 1

// Define the game state
typedef enum GameState {
    EMPTY,
    PLAYER_X,
    PLAYER_O
} GameState;

// Create the game board
typedef struct GameBoard {
    GameState board[BOARD_SIZE][BOARD_SIZE];
    int currentMove;
    int winner;
} GameBoard;

// Function to initialize the game board
void initializeGameBoard(GameBoard *board) {
    board->currentMove = 0;
    board->winner = 0;
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board->board[r][c] = EMPTY;
        }
    }
}

// Function to make a move on the game board
void makeMove(GameBoard *board, int move) {
    if (board->board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY) {
        return;
    }
    board->board[move / BOARD_SIZE][move % BOARD_SIZE] = PLAYER_X;
    board->currentMove++;
}

// Function to check if the player has won
int hasWon(GameBoard *board, int player) {
    // Check for row win
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (board->board[r][0] == player && board->board[r][1] == player && board->board[r][2] == player) {
            return 1;
        }
    }

    // Check for column win
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (board->board[0][c] == player && board->board[1][c] == player && board->board[2][c] == player) {
            return 1;
        }
    }

    // Check for diagonal win
    if (board->board[0][0] == player && board->board[1][1] == player && board->board[2][2] == player) {
        return 1;
    }

    // If all moves have been made and there has not been a win, it's a draw
    return 0;
}

// Function to play the game
void playGame(GameBoard *board) {
    // Initialize the game board
    initializeGameBoard(board);

    // Make the moves for each player
    int player = PLAYER_X;
    while (!hasWon(board, player) && board->currentMove < BOARD_SIZE * BOARD_SIZE) {
        int move = rand() % (BOARD_SIZE * BOARD_SIZE);
        makeMove(board, move);
        player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Check if the player has won or it's a draw
    if (hasWon(board, player)) {
        printf("Player %d has won!", player);
    } else {
        printf("It's a draw!");
    }
}

int main() {
    GameBoard board;
    playGame(&board);
    return 0;
}
//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: rigorous
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2

typedef struct Board {
    int board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
    int gameStatus;
} Board;

void initializeBoard(Board *board) {
    board->currentPlayer = PLAYER_X;
    board->gameStatus = 0;
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board->board[r][c] = 0;
        }
    }
}

void placeMove(Board *board, int row, int column) {
    if (board->board[row][column] != 0) {
        return;
    }
    board->board[row][column] = board->currentPlayer;
}

int checkWin(Board *board) {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (board->board[r][0] == board->board[r][1] && board->board[r][0] == board->board[r][2] && board->board[r][0] != 0) {
            return board->board[r][0];
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (board->board[0][c] == board->board[1][c] && board->board[0][c] == board->board[2][c] && board->board[0][c] != 0) {
            return board->board[0][c];
        }
    }

    // Check diagonals
    if (board->board[0][0] == board->board[1][1] && board->board[0][0] == board->board[2][2] && board->board[0][0] != 0) {
        return board->board[0][0];
    }

    // If all cells are filled and no winner, it's a draw
    return 0;
}

int main() {
    Board board;
    initializeBoard(&board);

    // Play the game
    while (!checkWin(&board)) {
        // Get the player's move
        int row = rand() % BOARD_SIZE;
        int column = rand() % BOARD_SIZE;

        // Place the move
        placeMove(&board, row, column);
    }

    // Print the winner or draw
    if (checkWin(&board) == PLAYER_X) {
        printf("Player X won!");
    } else if (checkWin(&board) == PLAYER_O) {
        printf("Player O won!");
    } else {
        printf("It's a draw!");
    }

    return 0;
}
//Gemma-7B DATASET v1.0 Category: Table Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLAYER 2
#define BOARD_SIZE 5

#define EMPTY_SPACE ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

typedef struct GameBoard {
    char board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
    int winner;
} GameBoard;

void initializeGameBoard(GameBoard *board) {
    board->currentPlayer = 0;
    board->winner = 0;
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board->board[r][c] = EMPTY_SPACE;
        }
    }
}

void makeMove(GameBoard *board, int row, int column) {
    if (board->board[row][column] != EMPTY_SPACE) {
        return;
    }

    board->board[row][column] = board->currentPlayer;

    if (board->currentPlayer == PLAYER_X) {
        board->currentPlayer = PLAYER_O;
    } else {
        board->currentPlayer = PLAYER_X;
    }
}

int checkWin(GameBoard *board) {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (board->board[r][0] == board->board[r][1] && board->board[r][0] == board->board[r][2] && board->board[r][0] == board->board[r][3] && board->board[r][0] == board->board[r][4]) {
            return board->board[r][0] - PLAYER_X;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (board->board[0][c] == board->board[1][c] && board->board[0][c] == board->board[2][c] && board->board[0][c] == board->board[3][c] && board->board[0][c] == board->board[4][c]) {
            return board->board[0][c] - PLAYER_X;
        }
    }

    // Check diagonals
    if (board->board[0][0] == board->board[1][1] && board->board[0][0] == board->board[2][2] && board->board[0][0] == board->board[3][3] && board->board[0][0] == board->board[4][4]) {
        return board->board[0][0] - PLAYER_X;
    }

    // If all moves are made and there is no winner, it's a draw
    return 0;
}

int main() {
    GameBoard board;
    initializeGameBoard(&board);

    // Game loop
    while (!checkWin(&board) && board.currentPlayer != MAX_PLAYER) {
        int row, column;
        printf("Enter row and column (1-4): ");
        scanf("%d %d", &row, &column);
        makeMove(&board, row, column);
    }

    // Check if there is a winner or a draw
    if (checkWin(&board) != 0) {
        printf("Winner: Player %c\n", board.board[board.winner][0] - PLAYER_X);
    } else {
        printf("Draw!\n");
    }

    return 0;
}
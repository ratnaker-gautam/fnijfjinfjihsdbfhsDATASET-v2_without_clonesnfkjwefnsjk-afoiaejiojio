//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_SPACE '-'

typedef struct GameBoard {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
    int gameWon;
} GameBoard;

int main() {
    GameBoard gameBoard;
    initGameBoard(&gameBoard);

    playGame(&gameBoard);

    return 0;
}

void initGameBoard(GameBoard *board) {
    board->currentPlayer = PLAYER_X;
    board->gameWon = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j] = EMPTY_SPACE;
        }
    }
}

void playGame(GameBoard *board) {
    int moveMade = 0;

    while (!board->gameWon && moveMade < 9) {
        makeMove(board);

        if (board->currentPlayer == PLAYER_X) {
            board->currentPlayer = PLAYER_O;
        } else {
            board->currentPlayer = PLAYER_X;
        }

        moveMade++;
    }

    if (board->gameWon) {
        printf("Player %c won!", board->currentPlayer);
    } else {
        printf("It's a draw!");
    }
}

void makeMove(GameBoard *board) {
    int row, column;

    printf("Enter the row (1-3): ");
    scanf("%d", &row);

    printf("Enter the column (1-3): ");
    scanf("%d", &column);

    if (board->board[row - 1][column - 1] == EMPTY_SPACE) {
        board->board[row - 1][column - 1] = board->currentPlayer;
    } else {
        printf("That space is already taken.");
    }
}
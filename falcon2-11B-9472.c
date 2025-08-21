//Falcon2-11B DATASET v1.0 Category: Chess engine ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Declaring the board structure
typedef struct {
    char board[8][8];
    char currentPlayer;
    int movesCount;
} Board;

// Function to print the board
void printBoard(Board board) {
    printf("Current player: %c\n", board.currentPlayer);
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c", board.board[i][j]);
        }
        printf("\n");
    }
    printf("Moves count: %d\n", board.movesCount);
}

// Function to get user input
void getUserInput(Board *board) {
    char input[2];
    printf("Enter the row number (1-8): ");
    scanf("%s", input);
    input[0] = input[0] - '0';
    input[1] = input[1] - '0';
    board->board[input[0] - 1][input[1] - 1] = board->currentPlayer;
    board->movesCount++;
    board->currentPlayer = 'w' - board->currentPlayer;
}

// Function to check if move is valid
bool isMoveValid(Board board, char row, char col) {
    return (row >= 1 && row <= 8) && (col >= 1 && col <= 8) && (board.board[row - 1][col - 1] == '.') && (board.board[row - 1][col - 1]!= 'w' && board.board[row - 1][col - 1]!= 'b');
}

// Function to check if game is over
bool isGameOver(Board board) {
    for (int i = 1; i < 8; i++) {
        for (int j = 1; j < 8; j++) {
            if (board.board[i - 1][j - 1] == 'b') {
                return true;
            }
        }
    }
    return false;
}

// Function to make a move
void makeMove(Board board, char row, char col) {
    if (isMoveValid(board, row, col)) {
        board.board[row - 1][col - 1] = board.currentPlayer;
        board.movesCount++;
        board.currentPlayer = 'w' - board.currentPlayer;
    }
}

// Function to check for a win
bool isWin(Board board, char player) {
    for (int i = 1; i < 8; i++) {
        for (int j = 1; j < 8; j++) {
            if (board.board[i - 1][j - 1] == player) {
                if (board.board[i - 1][j - 1] == player || board.board[i - 1][j - 1] == player) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Function to check for a draw
bool isDraw(Board board) {
    if (isGameOver(board) && isWin(board, 'w') && isWin(board, 'b')) {
        return true;
    }
    return false;
}

// Main function
int main() {
    Board board;
    board.currentPlayer = 'w';
    board.movesCount = 0;
    printBoard(board);

    while (!isGameOver(board)) {
        printf("Enter row and column (1-8): ");
        char rowInput[2], colInput[2];
        scanf("%s %s", rowInput, colInput);
        rowInput[0] = rowInput[0] - '0';
        rowInput[1] = rowInput[1] - '0';
        colInput[0] = colInput[0] - '0';
        colInput[1] = colInput[1] - '0';
        if (isMoveValid(board, rowInput[0], colInput[0])) {
            makeMove(board, rowInput[0], colInput[0]);
            printBoard(board);
        }
    }

    if (isGameOver(board)) {
        if (isWin(board, 'w')) {
            printf("Player 'w' wins!\n");
        } else if (isWin(board, 'b')) {
            printf("Player 'b' wins!\n");
        } else if (isDraw(board)) {
            printf("The game is a draw!\n");
        } else {
            printf("The game is a draw!\n");
        }
    }

    return 0;
}
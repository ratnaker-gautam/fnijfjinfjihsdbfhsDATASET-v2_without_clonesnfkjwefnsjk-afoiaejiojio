//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

// Function prototypes
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int movePiece(char board[BOARD_SIZE][BOARD_SIZE], int srcRow, int srcCol, int destRow, int destCol, char player);
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int srcRow, int srcCol, int destRow, int destCol, char player);
void switchPlayer(char *player);
int checkWinner(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer = 'W'; // W for white, B for black
    int srcRow, srcCol, destRow, destCol;

    initializeBoard(board);

    while (1) {
        displayBoard(board);
        printf("Player %c's turn. Enter move (source row, source column, destination row, destination column): ", currentPlayer);
        scanf("%d %d %d %d", &srcRow, &srcCol, &destRow, &destCol);

        if (movePiece(board, srcRow, srcCol, destRow, destCol, currentPlayer)) {
            if (checkWinner(board)) {
                displayBoard(board);
                printf("Player %c wins!\n", currentPlayer);
                break;
            }
            switchPlayer(&currentPlayer);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Set up the pieces on the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                board[i][j] = 'B'; // Black pieces
            } else if ((i + j) % 2 == 1 && i > 4) {
                board[i][j] = 'W'; // White pieces
            } else {
                board[i][j] = '.'; // Empty space
            }
        }
    }
}

void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int movePiece(char board[BOARD_SIZE][BOARD_SIZE], int srcRow, int srcCol, int destRow, int destCol, char player) {
    if (isValidMove(board, srcRow, srcCol, destRow, destCol, player)) {
        board[destRow][destCol] = player;
        board[srcRow][srcCol] = '.';
        return 1;
    }
    return 0;
}

int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int srcRow, int srcCol, int destRow, int destCol, char player) {
    // Check bounds
    if (srcRow < 0 || srcRow >= BOARD_SIZE || srcCol < 0 || srcCol >= BOARD_SIZE ||
        destRow < 0 || destRow >= BOARD_SIZE || destCol < 0 || destCol >= BOARD_SIZE) {
        return 0;
    }
    // Check if the source piece belongs to the current player
    if (board[srcRow][srcCol] != player) {
        return 0;
    }
    // Check if destination is empty
    if (board[destRow][destCol] != '.') {
        return 0;
    }
    // Check if moving to the correct direction based on the player's color
    int direction = (player == 'W') ? -1 : 1;
    if (destRow - srcRow != direction) {
        return 0;
    }

    if (abs(destCol - srcCol) != 1) {
        // Check for jumping
        if (abs(destCol - srcCol) == 2) {
            int jumpRow = (srcRow + destRow) / 2;
            int jumpCol = (srcCol + destCol) / 2;
            if (board[jumpRow][jumpCol] == (player == 'W' ? 'B' : 'W')) {
                board[jumpRow][jumpCol] = '.'; // Remove the jumped piece
                return 1; // Jump move valid
            }
        }
        return 0; // Move invalid if not a simple move or jump
    }
    return 1; // Valid move
}

void switchPlayer(char *player) {
    *player = (*player == 'W') ? 'B' : 'W';
}

int checkWinner(char board[BOARD_SIZE][BOARD_SIZE]) {
    int whiteCount = 0, blackCount = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'W') whiteCount++;
            if (board[i][j] == 'B') blackCount++;
        }
    }
    return (whiteCount == 0 || blackCount == 0);
}
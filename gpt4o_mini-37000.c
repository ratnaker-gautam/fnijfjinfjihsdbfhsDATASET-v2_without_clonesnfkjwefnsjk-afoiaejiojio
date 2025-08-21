//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY '.'
#define WHITE_PAWN 'W'
#define BLACK_PAWN 'B'

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int movePiece(char board[BOARD_SIZE][BOARD_SIZE], int srcX, int srcY, int destX, int destY, char player);
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int srcX, int srcY, int destX, int destY, char player);
int checkWinner(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer = WHITE_PAWN;
    int srcX, srcY, destX, destY;

    initializeBoard(board);

    while (1) {
        printBoard(board);
        
        if (checkWinner(board) != EMPTY) {
            printf("Player %c wins!\n", checkWinner(board));
            break;
        }

        printf("Player %c, enter source coordinates (row column): ", currentPlayer);
        scanf("%d %d", &srcX, &srcY);
        printf("Player %c, enter destination coordinates (row column): ", currentPlayer);
        scanf("%d %d", &destX, &destY);

        if (movePiece(board, srcX, srcY, destX, destY, currentPlayer)) {
            currentPlayer = (currentPlayer == WHITE_PAWN) ? BLACK_PAWN : WHITE_PAWN;
        } else {
            printf("Invalid move, try again!\n");
        }
    }

    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = EMPTY;
            } else if (i < 3) {
                board[i][j] = BLACK_PAWN;
            } else if (i > 4) {
                board[i][j] = WHITE_PAWN;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int movePiece(char board[BOARD_SIZE][BOARD_SIZE], int srcX, int srcY, int destX, int destY, char player) {
    if (isValidMove(board, srcX, srcY, destX, destY, player)) {
        // Move the piece
        board[destX][destY] = board[srcX][srcY];
        board[srcX][srcY] = EMPTY;

        // Check for captures
        int midX = (srcX + destX) / 2;
        int midY = (srcY + destY) / 2;
        if (abs(srcX - destX) == 2 && abs(srcY - destY) == 2) {
            board[midX][midY] = EMPTY;
        }
        
        return 1; // Move was successful
    }
    return 0; // Move was unsuccessful
}

int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int srcX, int srcY, int destX, int destY, char player) {
    if (srcX < 0 || srcX >= BOARD_SIZE || srcY < 0 || srcY >= BOARD_SIZE ||
        destX < 0 || destX >= BOARD_SIZE || destY < 0 || destY >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    if (board[srcX][srcY] != player) {
        return 0; // Not the player's piece
    }
    if (board[destX][destY] != EMPTY) {
        return 0; // Destination not empty
    }
    int dx = destX - srcX;
    int dy = destY - srcY;

    // Check for valid movement (diagonal and the correct number of spaces)
    if (abs(dx) == 1 && abs(dy) == 1) {
        return 1; // Move one space diagonally
    }
    else if (abs(dx) == 2 && abs(dy) == 2) {
        int midX = (srcX + destX) / 2;
        int midY = (srcY + destY) / 2;
        if (board[midX][midY] != EMPTY && board[midX][midY] != player) {
            return 1; // Jump over an opponent's piece
        }
    }

    return 0; // Invalid move
}

int checkWinner(char board[BOARD_SIZE][BOARD_SIZE]) {
    int whiteCount = 0, blackCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == WHITE_PAWN) {
                whiteCount++;
            } else if (board[i][j] == BLACK_PAWN) {
                blackCount++;
            }
        }
    }
    if (whiteCount == 0) {
        return BLACK_PAWN; // Black wins
    } else if (blackCount == 0) {
        return WHITE_PAWN; // White wins
    }
    return EMPTY; // No winner yet
}
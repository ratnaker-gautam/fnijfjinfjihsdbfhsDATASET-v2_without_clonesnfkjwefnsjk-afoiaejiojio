//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define PLAYER1 1
#define PLAYER2 2

char board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int isValidMove(int fromRow, int fromCol, int toRow, int toCol, int player);
int makeMove(int fromRow, int fromCol, int toRow, int toCol, int player);
int hasValidMoves(int player);
int isGameOver();
void switchPlayer(int *currentPlayer);

int main() {
    int currentPlayer = PLAYER1;
    int fromRow, fromCol, toRow, toCol;

    initializeBoard();

    while (!isGameOver()) {
        printBoard();
        printf("Player %d's turn. Enter your move (fromRow fromCol toRow toCol): ", currentPlayer);
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

        if (makeMove(fromRow, fromCol, toRow, toCol, currentPlayer)) {
            switchPlayer(&currentPlayer);
        } else {
            printf("Invalid move! Please try again.\n");
        }
    }

    printf("Game Over! Player %d wins!\n", currentPlayer == PLAYER1 ? PLAYER2 : PLAYER1);
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = PLAYER1;
                } else if (i > 4) {
                    board[i][j] = PLAYER2;
                } else {
                    board[i][j] = EMPTY;
                }
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard() {
    printf("Current Board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                printf(". ");
            } else if (board[i][j] == PLAYER1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
}

int isValidMove(int fromRow, int fromCol, int toRow, int toCol, int player) {
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE || board[toRow][toCol] != EMPTY) {
        return 0; // Move out of bounds or to a non-empty square
    }

    int direction = (player == PLAYER1) ? 1 : -1;
    if (fromRow + direction == toRow && (fromCol - 1 == toCol || fromCol + 1 == toCol)) {
        return 1; // Regular move
    } else if (fromRow + 2 * direction == toRow && (fromCol - 2 == toCol || fromCol + 2 == toCol)) {
        int jumpedRow = fromRow + direction;
        int jumpedCol = (fromCol + toCol) / 2;
        if (board[jumpedRow][jumpedCol] != EMPTY && board[jumpedRow][jumpedCol] != player) {
            return 1; // Jump move
        }
    }

    return 0; // Invalid move
}

int makeMove(int fromRow, int fromCol, int toRow, int toCol, int player) {
    if (!isValidMove(fromRow, fromCol, toRow, toCol, player)) {
        return 0; // Invalid move
    }

    // Make the move
    board[toRow][toCol] = player;
    board[fromRow][fromCol] = EMPTY;

    // Check for jump
    if (abs(fromRow - toRow) == 2) {
        int jumpedRow = (fromRow + toRow) / 2;
        int jumpedCol = (fromCol + toCol) / 2;
        board[jumpedRow][jumpedCol] = EMPTY; // Remove the jumped piece
    }

    return 1; // Move successful
}

int hasValidMoves(int player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == player) {
                for (int r = i - 2; r <= i + 2; r++) {
                    for (int c = j - 2; c <= j + 2; c++) {
                        if (isValidMove(i, j, r, c, player)) {
                            return 1; // At least one valid move
                        }
                    }
                }
            }
        }
    }
    return 0; // No valid moves
}

int isGameOver() {
    if (!hasValidMoves(PLAYER1) || !hasValidMoves(PLAYER2)) {
        return 1; // Game over
    }
    return 0; // Game still ongoing
}

void switchPlayer(int *currentPlayer) {
    *currentPlayer = (*currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
}
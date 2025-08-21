//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

char board[SIZE][SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int movePiece(int startRow, int startCol, int endRow, int endCol, char player);
int isValidMove(int startRow, int startCol, int endRow, int endCol, char player);
int isOpponentPiece(int row, int col, char player);
int hasValidMoves(char player);
void switchPlayer(char *player);

int main() {
    char currentPlayer = 'X'; // Player X starts
    int startRow, startCol, endRow, endCol;

    initializeBoard();

    while (1) {
        printBoard();
        if (!hasValidMoves(currentPlayer)) {
            printf("Player %c has no valid moves. Game over!\n", currentPlayer);
            break;
        }
        printf("Player %c, enter your move (startRow startCol endRow endCol): ", currentPlayer);
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

        if (movePiece(startRow, startCol, endRow, endCol, currentPlayer)) {
            switchPlayer(&currentPlayer);
        } else {
            printf("Invalid move, try again!\n");
        }
    }

    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    board[i][j] = 'O'; // Player O pieces
                } else if (i > 4) {
                    board[i][j] = 'X'; // Player X pieces
                } else {
                    board[i][j] = '-'; // Empty space
                }
            } else {
                board[i][j] = '-'; // Empty space
            }
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int movePiece(int startRow, int startCol, int endRow, int endCol, char player) {
    if (isValidMove(startRow, startCol, endRow, endCol, player)) {
        board[endRow][endCol] = player;
        board[startRow][startCol] = '-';
        return 1;
    }
    return 0;
}

int isValidMove(int startRow, int startCol, int endRow, int endCol, char player) {
    // Basic move validation
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return 0;
    }
    if (board[endRow][endCol] != '-') {
        return 0;
    }
    int direction = (player == 'X') ? 1 : -1; // X moves down, O moves up

    // Regular move
    if (endRow - startRow == direction && abs(endCol - startCol) == 1) {
        return 1;
    }

    // Capture move
    if (abs(endRow - startRow) == 2 && abs(endCol - startCol) == 2) {
        int midRow = (startRow + endRow) / 2;
        int midCol = (startCol + endCol) / 2;
        if (isOpponentPiece(midRow, midCol, player)) {
            return 1;
        }
    }
    
    return 0;
}

int isOpponentPiece(int row, int col, char player) {
    return board[row][col] != '-' && board[row][col] != player;
}

int hasValidMoves(char player) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player) {
                for (int dRow = -2; dRow <= 2; dRow++) {
                    for (int dCol = -2; dCol <= 2; dCol++) {
                        if (abs(dRow) == abs(dCol) && abs(dRow) <= 2) {
                            if (isValidMove(i, j, i + dRow, j + dCol, player)) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void switchPlayer(char *player) {
    *player = (*player == 'X') ? 'O' : 'X';
}
//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'
#define SIZE 8

char board[SIZE][SIZE];

// Function declarations
void initializeBoard();
void printBoard();
int isValidMove(int x1, int y1, int x2, int y2, char player);
int movePiece(int x1, int y1, int x2, int y2, char player);
int checkForWin();
void playGame();

int main() {
    playGame();
    return 0;
}

// Initialize the board with pieces
void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i % 2 == j % 2) {
                board[i][j] = EMPTY;
            } else if (i < 3) {
                board[i][j] = PLAYER1; // Player 1's pieces
            } else if (i > 4) {
                board[i][j] = PLAYER2; // Player 2's pieces
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

// Print the current state of the board
void printBoard() {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Check if a move is valid
int isValidMove(int x1, int y1, int x2, int y2, char player) {
    if (x2 < 0 || x2 >= SIZE || y2 < 0 || y2 >= SIZE) return 0;
    if (board[x1][y1] != player) return 0;
    if (board[x2][y2] != EMPTY) return 0;

    int dx = x2 - x1;
    int dy = y2 - y1;

    // Normal move
    if (abs(dx) == 1 && abs(dy) == 1) {
        return 1;
    }
    // Capture move
    if (abs(dx) == 2 && abs(dy) == 2) {
        int capturedX = (x1 + x2) / 2;
        int capturedY = (y1 + y2) / 2;
        char opponent = (player == PLAYER1) ? PLAYER2 : PLAYER1;
        if (board[capturedX][capturedY] == opponent) {
            return 1;
        }
    }
    return 0;
}

// Move the piece and handle capture
int movePiece(int x1, int y1, int x2, int y2, char player) {
    if (!isValidMove(x1, y1, x2, y2, player)) {
        return 0;
    }

    board[x2][y2] = player;
    board[x1][y1] = EMPTY;

    // Handle capture
    if (abs(x1 - x2) == 2) {
        int capturedX = (x1 + x2) / 2;
        int capturedY = (y1 + y2) / 2;
        board[capturedX][capturedY] = EMPTY;
    }

    return 1;
}

// Check if there is a winner
int checkForWin() {
    int player1Count = 0, player2Count = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1) player1Count++;
            if (board[i][j] == PLAYER2) player2Count++;
        }
    }

    if (player1Count == 0) return 2; // Player 2 wins
    if (player2Count == 0) return 1; // Player 1 wins
    return 0; // No winner yet
}

// Main game loop
void playGame() {
    initializeBoard();
    int currentPlayer = 1;
    int x1, y1, x2, y2;

    while (1) {
        printBoard();
        char playerSymbol = (currentPlayer == 1) ? PLAYER1 : PLAYER2;
        printf("Player %d's turn (use X Y to move to A B): ", currentPlayer);
        
        char fromCol, toCol;
        int fromRow, toRow;
        scanf(" %c %d %c %d", &fromCol, &fromRow, &toCol, &toRow);
        
        x1 = fromRow - 1;
        y1 = fromCol - 'A';
        x2 = toRow - 1;
        y2 = toCol - 'A';

        if (movePiece(x1, y1, x2, y2, playerSymbol)) {
            if (checkForWin()) {
                printBoard();
                printf("Player %d wins!\n", currentPlayer);
                break;
            }
            currentPlayer = (currentPlayer == 1) ? 2 : 1; // Switch player
        } else {
            printf("Invalid move, try again!\n");
        }
    }
}
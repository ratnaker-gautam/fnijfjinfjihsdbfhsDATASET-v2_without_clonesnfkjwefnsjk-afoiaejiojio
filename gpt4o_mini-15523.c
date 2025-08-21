//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

// Define player pieces
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int makeMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol, char player);
int isValidMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol, char player);
int gameOver(char board[SIZE][SIZE]);
void getMove(int *startRow, int *startCol, int *endRow, int *endCol);

int main() {
    char board[SIZE][SIZE];
    int startRow, startCol, endRow, endCol;
    char currentPlayer = PLAYER1;
    
    initializeBoard(board);
    
    while (!gameOver(board)) {
        displayBoard(board);
        printf("Player %c, enter your move (format: startRow startCol endRow endCol): ", currentPlayer);
        getMove(&startRow, &startCol, &endRow, &endCol);
        
        if (makeMove(board, startRow, startCol, endRow, endCol, currentPlayer)) {
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1; // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    
    printf("Game over! Final board:\n");
    displayBoard(board);
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i % 2 != j % 2) {
                if (i < 3) {
                    board[i][j] = PLAYER1; // Player 1 pieces
                } else if (i > 4) {
                    board[i][j] = PLAYER2; // Player 2 pieces
                } else {
                    board[i][j] = EMPTY; // Empty spots
                }
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int makeMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol, char player) {
    if (isValidMove(board, startRow, startCol, endRow, endCol, player)) {
        board[endRow][endCol] = player;
        board[startRow][startCol] = EMPTY;
        // Handle capturing
        if (abs(endRow - startRow) == 2) {
            int capturedRow = (startRow + endRow) / 2;
            int capturedCol = (startCol + endCol) / 2;
            board[capturedRow][capturedCol] = EMPTY; // Remove captured piece
        }
        return 1;
    }
    return 0;
}

int isValidMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol, char player) {
    // Ensure the move is within bounds
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return 0;
    }
    // Ensure the starting and ending positions are correct
    if (board[startRow][startCol] != player || board[endRow][endCol] != EMPTY) {
        return 0;
    }
    // Check the direction of the move
    int direction = (player == PLAYER1) ? 1 : -1;
    if ((endRow - startRow) * direction <= 0 || (abs(endCol - startCol) != abs(endRow - startRow))) {
        return 0;
    }
    // Check for capturing
    if (abs(endRow - startRow) == 2) {
        int capturedRow = (startRow + endRow) / 2;
        int capturedCol = (startCol + endCol) / 2;
        if (board[capturedRow][capturedCol] == EMPTY ||
            (board[capturedRow][capturedCol] == player)) {
            return 0;
        }
    }
    return 1;
}

int gameOver(char board[SIZE][SIZE]) {
    int player1Pieces = 0, player2Pieces = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1) {
                player1Pieces++;
            } else if (board[i][j] == PLAYER2) {
                player2Pieces++;
            }
        }
    }
    return player1Pieces == 0 || player2Pieces == 0;
}

void getMove(int *startRow, int *startCol, int *endRow, int *endCol) {
    scanf("%d %d %d %d", startRow, startCol, endRow, endCol);
}
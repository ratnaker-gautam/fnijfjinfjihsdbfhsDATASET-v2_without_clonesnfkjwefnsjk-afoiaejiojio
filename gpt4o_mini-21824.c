//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

// Function prototypes
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol, char playerPiece);
int movePiece(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol);
int checkWinner(char board[BOARD_SIZE][BOARD_SIZE]);
void playGame();

int main() {
    playGame();
    return 0;
}

void playGame() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    
    int currentPlayer = 1;
    char playerPiece;
    int fromRow, fromCol, toRow, toCol;

    while (1) {
        displayBoard(board);
        playerPiece = (currentPlayer == 1) ? 'X' : 'O';
        
        printf("Player %d's turn (%c). Enter move (fromRow fromCol toRow toCol): ", currentPlayer, playerPiece);
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

        if (isValidMove(board, fromRow, fromCol, toRow, toCol, playerPiece)) {
            movePiece(board, fromRow, fromCol, toRow, toCol);
            if (checkWinner(board) != 0) {
                displayBoard(board);
                printf("Player %d wins!\n", currentPlayer);
                break;
            }
            currentPlayer = (currentPlayer == 1) ? 2 : 1; // Switch players
        } else {
            printf("Invalid move, please try again.\n");
        }
    }
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                board[i][j] = 'X'; // Player 1
            } else if ((i + j) % 2 != 0 && i > 4) {
                board[i][j] = 'O'; // Player 2
            } else {
                board[i][j] = '.'; // Empty
            }
        }
    }
}

void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol, char playerPiece) {
    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    if (board[fromRow][fromCol] != playerPiece) {
        return 0; // No piece of player
    }
    if (board[toRow][toCol] != '.') {
        return 0; // Destination occupied
    }
    
    // Check for valid diagonal movement
    int rowDiff = toRow - fromRow;
    int colDiff = toCol - fromCol;
    
    if ((playerPiece == 'X' && rowDiff == -1 && abs(colDiff) == 1) || 
        (playerPiece == 'O' && rowDiff == 1 && abs(colDiff) == 1)) {
        return 1; // Normal move
    }
    
    // Check for jump move
    if ((playerPiece == 'X' && rowDiff == -2 && abs(colDiff) == 2 && 
         board[fromRow - 1][fromCol + (colDiff / 2)] == 'O') ||
        (playerPiece == 'O' && rowDiff == 2 && abs(colDiff) == 2 && 
         board[fromRow + 1][fromCol + (colDiff / 2)] == 'X')) {
        return 1; // Jump move
    }
    
    return 0; // Invalid move
}

int movePiece(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol]; // Move the piece
    board[fromRow][fromCol] = '.'; // Empty the previous position

    // Check for a jump move and remove the jumped piece
    if (abs(toRow - fromRow) == 2) {
        int jumpedRow = (fromRow + toRow) / 2;
        int jumpedCol = (fromCol + toCol) / 2;
        board[jumpedRow][jumpedCol] = '.'; // Remove the opponent's piece
    }
    return 1;
}

int checkWinner(char board[BOARD_SIZE][BOARD_SIZE]) {
    int xCount = 0, oCount = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'X') xCount++;
            if (board[i][j] == 'O') oCount++;
        }
    }
    if (xCount == 0) return 2; // Player 2 wins
    if (oCount == 0) return 1; // Player 1 wins
    return 0; // Continue game
}
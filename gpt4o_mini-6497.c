//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define BLACK 'B'
#define WHITE 'W'

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int isValidMove(char board[SIZE][SIZE], int fromRow, int fromCol, int toRow, int toCol, char player);
int makeMove(char board[SIZE][SIZE], int fromRow, int fromCol, int toRow, int toCol);
int hasValidMoves(char board[SIZE][SIZE], char player);
void playerTurn(char board[SIZE][SIZE], char player);
void freeSpaces(char board[SIZE][SIZE]);
void swap(char *a, char *b);

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = BLACK; // Start with Black player

    initializeBoard(board);
    
    while (1) {
        printBoard(board);
        if (!hasValidMoves(board, currentPlayer)) {
            printf("No valid moves left for %c. The other player wins!\n", currentPlayer);
            break;
        }
        playerTurn(board, currentPlayer);
        currentPlayer = (currentPlayer == BLACK) ? WHITE : BLACK; // Switch player
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                board[i][j] = BLACK; // Black pieces
            } else if ((i + j) % 2 == 1 && i > 4) {
                board[i][j] = WHITE; // White pieces
            } else {
                board[i][j] = EMPTY; // Empty space
            }
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(char board[SIZE][SIZE], int fromRow, int fromCol, int toRow, int toCol, char player) {
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) return 0; // Out of bounds
    if (board[toRow][toCol] != EMPTY) return 0; // Cannot move to an occupied space
    if (player == BLACK) {
        if (toRow - fromRow != 1 || abs(toCol - fromCol) != 1) return 0; // Simple rule for Black
    } else {
        if (fromRow - toRow != 1 || abs(toCol - fromCol) != 1) return 0; // Simple rule for White
    }
    return 1;
}

int makeMove(char board[SIZE][SIZE], int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol]; // Move piece
    board[fromRow][fromCol] = EMPTY; // Empty the original space
    return 1; // Move success
}

int hasValidMoves(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player) {
                // Check all possible moves from current piece
                if (isValidMove(board, i, j, i + 1, j + 1, player) || // Move forward right
                    isValidMove(board, i, j, i + 1, j - 1, player) || // Move forward left
                    isValidMove(board, i, j, i - 1, j + 1, player) || // Move backward right
                    isValidMove(board, i, j, i - 1, j - 1, player)) { // Move backward left
                    return 1; // Valid move exists
                }
            }
        }
    }
    return 0; // No valid moves
}

void playerTurn(char board[SIZE][SIZE], char player) {
    char fromColChar, toColChar;
    int fromRow, toRow;
    printf("Player %c's turn. Enter move (fromRow fromCol toRow toCol): ", player);
    scanf(" %d %c %d %c", &fromRow, &fromColChar, &toRow, &toColChar);
    
    // Convert user input to board indices
    int fromCol = fromColChar - 'A';
    int toCol = toColChar - 'A';
    fromRow--; // Adjust for 0-based index
    toRow--;

    if (isValidMove(board, fromRow, fromCol, toRow, toCol, player)) {
        makeMove(board, fromRow, fromCol, toRow, toCol);
    } else {
        printf("Invalid move! Try again.\n");
        playerTurn(board, player); // Retry the turn in case of invalid input
    }
}
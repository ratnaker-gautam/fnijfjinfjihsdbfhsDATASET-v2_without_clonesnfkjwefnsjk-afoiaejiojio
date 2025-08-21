//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8  // Size of the checkers board
#define EMPTY 0
#define BLACK 1
#define WHITE 2

// Function prototypes
void initializeBoard(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE]);
int isValidMove(int board[SIZE][SIZE], int startX, int startY, int endX, int endY, int player);
int canCapture(int board[SIZE][SIZE], int startX, int startY, int player);
void makeMove(int board[SIZE][SIZE], int startX, int startY, int endX, int endY);
void playGame();
int isGameOver(int board[SIZE][SIZE], int player);

int main() {
    playGame(); // Start the game
    return 0;
}

void initializeBoard(int board[SIZE][SIZE]) {
    // Set up the checkers board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    
    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            board[i][j] = WHITE; // Place white pieces
        }
    }

    for (int i = 5; i < 8; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            board[i][j] = BLACK; // Place black pieces
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    // Print the board
    system("clear"); // Clear the screen for better visibility
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i); // Print line numbers
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == BLACK) {
                printf("B "); // Black pieces
            } else if (board[i][j] == WHITE) {
                printf("W "); // White pieces
            } else {
                printf(". "); // Empty square
            }
        }
        printf("\n");
    }
}

int isValidMove(int board[SIZE][SIZE], int startX, int startY, int endX, int endY, int player) {
    // Check if the move is valid
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE || board[endX][endY] != EMPTY) {
        return 0; // Out of bounds or destination not empty
    }

    if (player == WHITE) {
        if (startX - endX == 1 && abs(startY - endY) == 1) {
            return 1; // Normal move
        } else if (startX - endX == 2 && abs(startY - endY) == 2) {
            int middleX = (startX + endX) / 2;
            int middleY = (startY + endY) / 2;
            if (board[middleX][middleY] == BLACK) {
                return 1; // Capture move
            }
        }
    } else {
        if (endX - startX == 1 && abs(startY - endY) == 1) {
            return 1; // Normal move
        } else if (endX - startX == 2 && abs(startY - endY) == 2) {
            int middleX = (startX + endX) / 2;
            int middleY = (startY + endY) / 2;
            if (board[middleX][middleY] == WHITE) {
                return 1; // Capture move
            }
        }
    }
    return 0; // Invalid move
}

void makeMove(int board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    // Execute the move
    int player = board[startX][startY];
    board[endX][endY] = player; // Move the player piece to the new location
    board[startX][startY] = EMPTY; // Empty the original spot

    // Handle capture
    if (abs(endX - startX) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        board[middleX][middleY] = EMPTY; // Remove the captured piece
    }
}

int canCapture(int board[SIZE][SIZE], int startX, int startY, int player) {
    // Check if there's a capture available
    for (int dX = -2; dX <= 2; dX += 2) {
        for (int dY = -2; dY <= 2; dY += 2) {
            if (abs(dX) == abs(dY) && isValidMove(board, startX, startY, startX + dX, startY + dY, player)) {
                return 1; // Found a capture
            }
        }
    }
    return 0; // No captures available
}

int isGameOver(int board[SIZE][SIZE], int player) {
    // Check for game over condition
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player && canCapture(board, i, j, player)) {
                return 0; // Game is not over
            }
        }
    }
    return 1; // Game is over
}

void playGame() {
    int board[SIZE][SIZE];
    initializeBoard(board);
    int currentPlayer = WHITE;

    while (1) {
        printBoard(board);
        if (isGameOver(board, BLACK) && currentPlayer == BLACK) {
            printf("White wins!\n");
            break;
        }
        if (isGameOver(board, WHITE) && currentPlayer == WHITE) {
            printf("Black wins!\n");
            break;
        }

        char colStart, colEnd;
        int rowStart, rowEnd;
        printf("Player %s, enter your move (e.g., A3 B4): ", currentPlayer == WHITE ? "White" : "Black");
        scanf(" %c%d %c%d", &colStart, &rowStart, &colEnd, &rowEnd);
        
        int startX = SIZE - rowStart;
        int startY = colStart - 'A';
        int endX = SIZE - rowEnd;
        int endY = colEnd - 'A';

        if (isValidMove(board, startX, startY, endX, endY, currentPlayer)) {
            makeMove(board, startX, startY, endX, endY);
            currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE; // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}
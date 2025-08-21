//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

char board[SIZE][SIZE];

// Function to initialize the checkers board
void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = 'B'; // Black pieces
                } else if (i > 4) {
                    board[i][j] = 'R'; // Red pieces
                } else {
                    board[i][j] = '.'; // Empty spaces
                }
            } else {
                board[i][j] = ' '; // Space for non-playable squares
            }
        }
    }
}

// Function to print the checkers board
void printBoard() {
    printf("   A B C D E F G H\n");
    printf("  -----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n  -----------------\n");
    }
}

// Function to check the validity of the move
int isValidMove(int fromX, int fromY, int toX, int toY, char player) {
    int direction = player == 'R' ? 1 : -1; // Determine direction based on player
    if (toX < 0 || toX >= SIZE || toY < 0 || toY >= SIZE) return 0; // Out of bounds

    if (board[toX][toY] != '.' || (fromX + direction != toX)) return 0; // Must be empty and diagonal

    // Normal move
    if (abs(fromY - toY) == 1 && (toX - fromX) == direction) 
        return 1;

    // Capture logic
    if (abs(fromY - toY) == 2 && (toX - fromX) == 2 * direction) {
        int midX = (fromX + toX) / 2;
        int midY = (fromY + toY) / 2;
        return (board[midX][midY] != '.' && board[midX][midY] != player);
    }

    return 0;
}

// Function to make a move
void makeMove(int fromX, int fromY, int toX, int toY) {
    char temp = board[fromX][fromY];
    board[toX][toY] = temp; // Move piece
    board[fromX][fromY] = '.'; // Vacate old position

    // Check for capture
    if (abs(fromX - toX) == 2) {
        int midX = (fromX + toX) / 2;
        int midY = (fromY + toY) / 2;
        board[midX][midY] = '.'; // Remove captured piece
    }
}

// Function for a player's turn
int playerTurn(char player) {
    int fromX, fromY, toX, toY;
    char fromCol, toCol;

    printf("%c's turn. Please enter your move (e.g., A1 B2): ", player);
    scanf(" %c%d %c%d", &fromCol, &fromX, &toCol, &toX);

    fromY = fromCol - 'A';
    fromX -= 1;
    toY = toCol - 'A';
    toX -= 1;

    if (isValidMove(fromX, fromY, toX, toY, player)) {
        makeMove(fromX, fromY, toX, toY);
        return 1; // Move successful
    } else {
        printf("Invalid move. Try again.\n");
        return 0; // Move failed
    }
}

// Main function for game loop
int main() {
    initializeBoard();
    printBoard();

    char currentPlayer = 'R'; // Red starts first
    while (1) {
        printBoard();
        while (!playerTurn(currentPlayer)); // Keep asking for a valid move

        // Switch player
        currentPlayer = (currentPlayer == 'R') ? 'B' : 'R';
    }

    return 0;
}
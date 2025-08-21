//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

char board[SIZE][SIZE];

// Function to initialize the game board
void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) board[i][j] = 'b'; // Black pieces
                else if (i > 4) board[i][j] = 'r'; // Red pieces
                else board[i][j] = ' '; // Empty spaces
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

// Function to print the board
void printBoard() {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

// Function to check if the move is valid
int isValidMove(int fromRow, int fromCol, int toRow, int toCol, char player) {
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) return 0;
    if (board[toRow][toCol] != ' ') return 0; // Target space must be empty

    // Check for simple move
    if (player == 'r') {
        if (fromRow - 1 == toRow && (fromCol - 1 == toCol || fromCol + 1 == toCol)) {
            return 1;
        }
    } else if (player == 'b') {
        if (fromRow + 1 == toRow && (fromCol - 1 == toCol || fromCol + 1 == toCol)) {
            return 1;
        }
    }
    
    // Check for capturing move
    if (player == 'r' && fromRow - 2 == toRow) {
        if (fromCol - 2 == toCol && board[fromRow - 1][fromCol - 1] == 'b') return 1;
        if (fromCol + 2 == toCol && board[fromRow - 1][fromCol + 1] == 'b') return 1;
    } else if (player == 'b' && fromRow + 2 == toRow) {
        if (fromCol - 2 == toCol && board[fromRow + 1][fromCol - 1] == 'r') return 1;
        if (fromCol + 2 == toCol && board[fromRow + 1][fromCol + 1] == 'r') return 1;
    }
    
    return 0;
}

// Function to make a move
void makeMove(int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = ' ';
    
    // Check if a capture happened
    if (abs(fromRow - toRow) == 2) {
        int capturedRow = (fromRow + toRow) / 2;
        int capturedCol = (fromCol + toCol) / 2;
        board[capturedRow][capturedCol] = ' ';
    }
}

// Function to get user input
void getInput(char player, int* fromRow, int* fromCol, int* toRow, int* toCol) {
    char startCol, endCol;
    printf("Player %c, enter your move (e.g., a3-b4): ", player);
    char input[10];
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%c%d-%c%d", &startCol, fromRow, &endCol, toRow);
    
    *fromCol = startCol - 'a';
    *toCol = endCol - 'a';
    (*fromRow)--;
    (*toRow)--;
}

int main() {
    initializeBoard();
    printBoard();
    
    char currentPlayer = 'r';
    
    while (1) {
        int fromRow, fromCol, toRow, toCol;
        getInput(currentPlayer, &fromRow, &fromCol, &toRow, &toCol);
        
        if (isValidMove(fromRow, fromCol, toRow, toCol, currentPlayer)) {
            makeMove(fromRow, fromCol, toRow, toCol);
            printBoard();
            currentPlayer = (currentPlayer == 'r') ? 'b' : 'r'; // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    
    return 0;
}
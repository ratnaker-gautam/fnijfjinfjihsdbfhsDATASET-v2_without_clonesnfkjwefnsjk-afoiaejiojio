//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

// Chess pieces representation
#define EMPTY '.'
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'N'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'K'

char board[BOARD_SIZE][BOARD_SIZE];

// Function declarations
void initializeBoard();
void printBoard();
bool movePiece(int startX, int startY, int endX, int endY);
bool isValidMove(int startX, int startY, int endX, int endY);
int evaluateBoard();
void aiMove();
void playerMove();

int main() {
    initializeBoard();
    printBoard();

    while (true) {
        playerMove();
        printBoard();
        if (evaluateBoard() < 0) {
            printf("AI wins!\n");
            break;
        }
        aiMove();
        printBoard();
        if (evaluateBoard() > 0) {
            printf("Player wins!\n");
            break;
        }
    }

    return 0;
}

// Initializes the chess board to the starting position
void initializeBoard() {
    const char* initialSetup[BOARD_SIZE] = {
        "RNBQKBNR",
        "PPPPPPPP",
        "........",
        "........",
        "........",
        "........",
        "pppppppp",
        "rnbqkbnr"
    };
    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(board[i], initialSetup[i]);
    }
}

// Prints the chess board
void printBoard() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Moves a piece on the board
bool movePiece(int startX, int startY, int endX, int endY) {
    if (isValidMove(startX, startY, endX, endY)) {
        board[endX][endY] = board[startX][startY];
        board[startX][startY] = EMPTY;
        return true;
    }
    return false;
}

// Validates the move for a piece (Basic validation)
bool isValidMove(int startX, int startY, int endX, int endY) {
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return false;
    }
    if (board[startX][startY] == EMPTY || board[endX][endY] != EMPTY) {
        return false;
    }
    
    // Simple rule for a pawn (can be expanded for more pieces)
    if (board[startX][startY] == PAWN) {
        if (startX == 6) { // Black Pawn
            return (endX == startX - 1 && endY == startY) || (endX == startX - 2 && startY == endY && startX == 6);
        } else if (startX == 1) { // White Pawn
            return (endX == startX + 1 && endY == startY) || (endX == startX + 2 && startY == endY && startX == 1);
        }
    }
    // Add more rules for other pieces here...

    return true; // Default to true for simplicity in this basic implementation
}

// Evaluates the board (higher value for player, lower for AI)
int evaluateBoard() {
    int result = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = board[i][j];
            if (piece == PAWN) result += 1;
            else if (piece == ROOK) result += 5;
            else if (piece == KNIGHT) result += 3;
            else if (piece == BISHOP) result += 3;
            else if (piece == QUEEN) result += 9;
            else if (piece == KING) result += 100; // game ending piece
            else if (piece >= 'a' && piece <= 'z') result -= 1; // Simple capture mechanism for AI
            else if (piece >= 'A' && piece <= 'Z') result -= 5; 
        }
    }
    return result;
}

// AI makes a simple move
void aiMove() {
    printf("AI is making a move...\n");
    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            if (board[x][y] >= 'a' && board[x][y] <= 'z') { // AI-controlled pieces (lowercase)
                for (int newX = 0; newX < BOARD_SIZE; newX++) {
                    for (int newY = 0; newY < BOARD_SIZE; newY++) {
                        if (movePiece(x, y, newX, newY)) {
                            return;
                        }
                    }
                }
            }
        }
    }
}

// Player makes a manual move
void playerMove() {
    int startX, startY, endX, endY;
    printf("Enter your move (startX startY endX endY): ");
    scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
    if (!movePiece(startX, startY, endX, endY)) {
        printf("Invalid move, please try again.\n");
        playerMove();
    }
}
//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard();
void printBoard();
int isValidMove(int startX, int startY, int endX, int endY);
void movePiece(int startX, int startY, int endX, int endY);
void aiMove();
int isGameOver();

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeBoard();
    
    while (1) {
        printBoard();
        
        if (isGameOver()) {
            printf("Game Over!\n");
            break;
        }
        
        int startX, startY, endX, endY;
        printf("Your move (format: x1 y1 x2 y2): ");
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
        
        if (isValidMove(startX, startY, endX, endY)) {
            movePiece(startX, startY, endX, endY);
        } else {
            printf("Invalid move! Try again.\n");
            continue;
        }
        
        if (isGameOver()) {
            printBoard();
            printf("Game Over!\n");
            break;
        }
        
        printf("AI is making its move...\n");
        aiMove();
    }
    
    return 0;
}

void initializeBoard() {
    const char* pieces = "rnbqkpRNBQKP";
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i == 1) board[i][j] = 'P'; // White Pawns
            else if (i == 6) board[i][j] = 'p'; // Black Pawns
            else if (i == 0) board[i][j] = pieces[j]; // White pieces
            else if (i == 7) board[i][j] = pieces[j + 6]; // Black pieces
            else board[i][j] = '.'; // Empty square
        }
    }
}

void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Simple validation: Check within bounds and destination is not occupied by same color
    if (startX < 0 || startX >= BOARD_SIZE || 
        startY < 0 || startY >= BOARD_SIZE || 
        endX < 0 || endX >= BOARD_SIZE || 
        endY < 0 || endY >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    if (((board[startX][startY] >= 'A' && board[startX][startY] <= 'Z') && 
         (board[endX][endY] >= 'A' && board[endX][endY] <= 'Z')) || // Same color on target
        ((board[startX][startY] >= 'a' && board[startX][startY] <= 'z') && 
         (board[endX][endY] >= 'a' && board[endX][endY] <= 'z'))) {
        return 0; // Same color on target
    }
    return 1; // Valid move
}

void movePiece(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = '.';
}

void aiMove() {
    while (1) {
        int startX = rand() % BOARD_SIZE;
        int startY = rand() % BOARD_SIZE;
        int endX = rand() % BOARD_SIZE;
        int endY = rand() % BOARD_SIZE;

        if (isValidMove(startX, startY, endX, endY)) {
            movePiece(startX, startY, endX, endY);
            break; // Move made successfully
        }
    }
}

int isGameOver() {
    // Here we keep it simple: just return 0 (no real game over checking)
    // You may implement game over conditions such as checkmate or stalemate
    return 0;
}
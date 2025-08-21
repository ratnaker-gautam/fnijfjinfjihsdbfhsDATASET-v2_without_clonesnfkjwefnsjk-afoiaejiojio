//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function Prototypes
void initializeBoard(char board[HEIGHT][WIDTH]);
void printBoard(char board[HEIGHT][WIDTH]);
void updateBoard(char board[HEIGHT][WIDTH]);
int countNeighbors(char board[HEIGHT][WIDTH], int x, int y);
void clearScreen();

int main() {
    char board[HEIGHT][WIDTH];
    
    printf("🎉 Welcome to the Game of Life! 🌱\n\n");
    initializeBoard(board);
    
    while (1) {
        clearScreen();
        printBoard(board);
        updateBoard(board);
        usleep(300000); // Sleep for 300 milliseconds to speed up execution
    }
    
    return 0;
}

void initializeBoard(char board[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void printBoard(char board[HEIGHT][WIDTH]) {
    printf("🌼 Current State of Life 🌼\n\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("  %c  ", board[i][j]);
        }
        printf("\n\n");
    }
    printf("Press Ctrl+C to exit this joyful game. 😄\n");
}

void updateBoard(char board[HEIGHT][WIDTH]) {
    char newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    newBoard[i][j] = DEAD; // Dies
                } else {
                    newBoard[i][j] = ALIVE; // Lives
                }
            } else {
                if (neighbors == 3) {
                    newBoard[i][j] = ALIVE; // Reborn
                } else {
                    newBoard[i][j] = DEAD; // Stays dead
                }
            }
        }
    }
    // Copy new board to current board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int countNeighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int newX = x + dx;
            int newY = y + dy;
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                if (board[newX][newY] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void clearScreen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}
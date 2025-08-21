//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // For usleep function
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initializeBoard(int board[HEIGHT][WIDTH]);
void printBoard(int board[HEIGHT][WIDTH]);
void updateBoard(int board[HEIGHT][WIDTH]);
void copyBoard(int source[HEIGHT][WIDTH], int destination[HEIGHT][WIDTH]);
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y);
void clearConsole();

int main() {
    int board[HEIGHT][WIDTH];
    int generations = 100; 

    initializeBoard(board);

    for (int gen = 0; gen < generations; gen++) {
        clearConsole();
        printBoard(board);
        updateBoard(board);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}

void initializeBoard(int board[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed the random number generator
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2; // Randomly assign 0s and 1s
        }
    }
}

void printBoard(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[y][x] == 1) {
                printf("■ "); // Alive cell
            } else {
                printf("□ "); // Dead cell
            }
        }
        printf("\n");
    }
    printf("\n");
}

void updateBoard(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];
    copyBoard(board, newBoard);
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(board, x, y);

            // Applying the rules of the Game of Life
            if (board[y][x] == 1) {
                // Rule 1 & 3
                if (neighbors < 2 || neighbors > 3) {
                    newBoard[y][x] = 0; // Dies
                }
            } else {
                // Rule 4
                if (neighbors == 3) {
                    newBoard[y][x] = 1; // Comes to life
                }
            }
        }
    }

    copyBoard(newBoard, board);
}

void copyBoard(int source[HEIGHT][WIDTH], int destination[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            destination[y][x] = source[y][x];
        }
    }
}

int countNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the current cell
            int newX = x + dx;
            int newY = y + dy;

            // Check within bounds
            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                count += board[newY][newX];
            }
        }
    }

    return count;
}

void clearConsole() {
    // ANSI escape code to clear the console
    printf("\033[H\033[J");
}
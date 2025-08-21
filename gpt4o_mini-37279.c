//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

void initialize(int board[HEIGHT][WIDTH]);
void printBoard(int board[HEIGHT][WIDTH]);
void updateBoard(int board[HEIGHT][WIDTH]);
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y);

int main() {
    int board[HEIGHT][WIDTH];
    srand(time(0));
    
    initialize(board);
    
    while (1) {
        system("clear");  // Clear the terminal window
        printBoard(board);
        updateBoard(board);
        usleep(100000);   // Sleep for 100 milliseconds
    }
    
    return 0;
}

// Initialize the board with random living cells
void initialize(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2;  // Randomly assign 0 (dead) or 1 (alive)
        }
    }
}

// Print the current state of the board
void printBoard(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[y][x] == 1) {
                printf("■ ");  // Living cell
            } else {
                printf("□ ");  // Dead cell
            }
        }
        printf("\n");
    }
}

// Update the board to the next state based on the Game of Life rules
void updateBoard(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(board, x, y);
            
            if (board[y][x] == 1) {
                // Cell is alive
                if (neighbors < 2 || neighbors > 3) {
                    newBoard[y][x] = 0;  // Cell dies
                } else {
                    newBoard[y][x] = 1;  // Cell stays alive
                }
            } else {
                // Cell is dead
                if (neighbors == 3) {
                    newBoard[y][x] = 1;  // Cell becomes alive
                } else {
                    newBoard[y][x] = 0;  // Cell stays dead
                }
            }
        }
    }

    // Copy the new state into the original board
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = newBoard[y][x];
        }
    }
}

// Count the number of alive neighbors around a cell
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;  // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            // Check for bounds
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += board[ny][nx];
            }
        }
    }
    return count;
}
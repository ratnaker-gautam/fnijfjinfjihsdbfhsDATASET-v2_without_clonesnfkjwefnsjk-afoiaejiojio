//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the size of the board
#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initializeBoard(int board[HEIGHT][WIDTH]);
void printBoard(int board[HEIGHT][WIDTH]);
void updateBoard(int board[HEIGHT][WIDTH]);
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y);

int main() {
    int board[HEIGHT][WIDTH];

    // Initialize the game board
    initializeBoard(board);

    // Main game loop
    while (1) {
        // Clear the console (Linux)
        printf("\033[H\033[J");
        
        // Print the current board
        printBoard(board);
        
        // Update the board for the next generation
        updateBoard(board);
        
        // Pause for a moment to visualize the changes
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}

// Initialize the game board with random values
void initializeBoard(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2; // Randomly set cells to alive (1) or dead (0)
        }
    }

    // Optional: You can uncomment below to set a specific pattern, e.g., a glider
    /*
    board[1][0] = 1;
    board[2][1] = 1;
    board[0][2] = 1;
    board[1][2] = 1;
    board[2][2] = 1;
    */
}

// Print the board to the console
void printBoard(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[y][x] == 1) {
                printf("■ "); // Print a filled box for alive cells
            } else {
                printf("□ "); // Print an empty box for dead cells
            }
        }
        printf("\n");
    }
}

// Update the board according to the Game of Life rules
void updateBoard(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH] = {0}; // New board to hold next generation state

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(board, x, y);
            
            // Apply the rules of the Game of Life
            if (board[y][x] == 1 && (aliveNeighbors == 2 || aliveNeighbors == 3)) {
                newBoard[y][x] = 1; // Cell stays alive
            } else if (board[y][x] == 0 && aliveNeighbors == 3) {
                newBoard[y][x] = 1; // Cell becomes alive
            } else {
                newBoard[y][x] = 0; // Cell stays or becomes dead
            }
        }
    }

    // Copy new board state back to the original board
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = newBoard[y][x];
        }
    }
}

// Count alive neighbors around a given cell
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    // Check all 8 possible neighbors
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the cell itself
            int newX = x + dx;
            int newY = y + dy;

            // Check for boundaries
            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                count += board[newY][newX]; // Increment count if neighbor is alive
            }
        }
    }

    return count;
}
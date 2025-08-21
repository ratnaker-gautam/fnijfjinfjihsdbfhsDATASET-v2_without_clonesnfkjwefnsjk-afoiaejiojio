//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initializeBoard(int board[HEIGHT][WIDTH]);
void printBoard(int board[HEIGHT][WIDTH]);
void updateBoard(int board[HEIGHT][WIDTH]);
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y);

int main() {
    int board[HEIGHT][WIDTH];
    
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the board with random live or dead cells
    initializeBoard(board);

    // Start the game loop
    while (1) {
        // Print the current state of the board
        printBoard(board);
        
        // Update the state of the board for the next generation
        updateBoard(board);
        
        // Wait before the next iteration
        usleep(200000); // Sleep for 200 milliseconds
        printf("\033[H\033[J"); // Clear the terminal screen
    }

    return 0;
}

void initializeBoard(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2; // Randomly set cells to alive (1) or dead (0)
        }
    }
}

void printBoard(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[y][x] == 1) {
                printf("■ "); // Print a live cell
            } else {
                printf("□ "); // Print a dead cell
            }
        }
        printf("\n");
    }
    printf("\n");
}

void updateBoard(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(board, x, y);
            // Game of Life rules
            if (board[y][x] == 1) {
                // Any live cell with two or three live neighbours survives.
                newBoard[y][x] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                // Any dead cell with exactly three live neighbours becomes a live cell.
                newBoard[y][x] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy newBoard into board
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = newBoard[y][x];
        }
    }
}

int countNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) {
                continue; // Skip the cell itself
            }
            int newX = x + dx;
            int newY = y + dy;
            // Check if the neighbor is within the bounds of the board
            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                count += board[newY][newX]; // Count live neighbors
            }
        }
    }

    return count;
}
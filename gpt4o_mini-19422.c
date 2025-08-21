//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'
#define ALIVE_COLOR "\033[1;32m"
#define DEAD_COLOR "\033[0;37m"
#define RESET_COLOR "\033[0m"

// Function to initialize the board with random cells
void initialize(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Function to print the board in the console
void printBoard(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == ALIVE) {
                printf(ALIVE_COLOR "%c " RESET_COLOR, ALIVE);
            } else {
                printf(DEAD_COLOR "%c " RESET_COLOR, DEAD);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Function to count the number of alive neighbors around a specific cell
int countAliveNeighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = (x + i + HEIGHT) % HEIGHT; // Wrap around vertically
            int ny = (y + j + WIDTH) % WIDTH; // Wrap around horizontally
            if (board[nx][ny] == ALIVE) count++;
        }
    }
    return count;
}

// Function to update the board based on the rules of the Game of Life
void updateBoard(char oldBoard[HEIGHT][WIDTH], char newBoard[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countAliveNeighbors(oldBoard, i, j);
            if (oldBoard[i][j] == ALIVE) {
                newBoard[i][j] = (aliveNeighbors < 2 || aliveNeighbors > 3) ? DEAD : ALIVE; // Death Rules
            } else {
                newBoard[i][j] = (aliveNeighbors == 3) ? ALIVE : DEAD; // Birth Rule
            }
        }
    }
}

// Function to clear the console - works on Linux with ANSI escape codes
void clearConsole() {
    printf("\033[H\033[J");
}

// Main function to run the Game of Life
int main() {
    char board[HEIGHT][WIDTH];
    char newBoard[HEIGHT][WIDTH];

    // Seed the random number generator
    srand(time(0));

    // Initialize the board
    initialize(board);

    while (1) {
        clearConsole();
        
        // Print the current state of the board
        printBoard(board);

        // Update the board for the next generation
        updateBoard(board, newBoard);

        // Copy newBoard to oldBoard for the next iteration
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                board[i][j] = newBoard[i][j];
            }
        }

        // Delay to make the simulation visible
        usleep(200000); // Sleep for 0.2 seconds
    }

    return 0;
}
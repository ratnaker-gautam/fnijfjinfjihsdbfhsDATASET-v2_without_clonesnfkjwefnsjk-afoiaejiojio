//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROWS 20
#define COLS 40

// Function prototypes
void initializeGrid(int grid[ROWS][COLS]);
void printGrid(int grid[ROWS][COLS]);
void updateGrid(int grid[ROWS][COLS]);
int getAliveNeighbors(int grid[ROWS][COLS], int x, int y);

int main() {
    int grid[ROWS][COLS];
    char choice;

    srand(time(NULL)); // Seed for random alive cells

    // Initialize the grid
    initializeGrid(grid);
    
    printf("Welcome to the Cheerful Game of Life!\n");
    printf("You can watch the magic of life unfold! Press 's' to start or 'q' to quit: ");
    
    while(1) {
        choice = getchar();
        if (choice == 'q') {
            printf("Thank you for playing! Goodbye!\n");
            break;
        }
        if (choice == 's') {
            printf("Starting the simulation! Watch as the world comes to life!\n\n");
            while (1) {
                printGrid(grid);
                updateGrid(grid);
                usleep(200000); // Sleep for 0.2 seconds
                printf("\nPress 'q' to quit the simulation or 's' to continue...\n");
                
                // Check for user input to quit or keep going
                choice = getchar();
                getchar(); // Consume newline
                if (choice == 'q') {
                    printf("You chose to stop the simulation! Thank you for playing!\n");
                    break;
                }
                // Uncommenting this line allows repeating 's' to continue without quitting
                // else if (choice != 's') { printf("Invalid input, continuing simulation...\n"); }
            }
        }
    }
    return 0;
}

void initializeGrid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2; // Randomly populate the grid
        }
    }
}

void printGrid(int grid[ROWS][COLS]) {
    printf("\033[H\033[J"); // Clear screen (ANSI escape code)
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("💚"); // Alive cell
            } else {
                printf("⬜"); // Dead cell
            }
        }
        printf("\n");
    }
    printf("Happy cells dance and dead cells rest! 🌈\n");
}

void updateGrid(int grid[ROWS][COLS]) {
    int newGrid[ROWS][COLS];
    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int aliveNeighbors = getAliveNeighbors(grid, i, j);
            if (grid[i][j] == 1) {
                // Rule 1 or Rule 3
                newGrid[i][j] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
            } else {
                // Rule 4
                newGrid[i][j] = (aliveNeighbors == 3) ? 1 : 0;
            }
        }
    }
    
    // Copy newGrid to grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int getAliveNeighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}
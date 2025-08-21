//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define ALIVE 1
#define DEAD 0

// Function to initialize the grid
void initialize(int grid[][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            grid[i][j] = DEAD;
        }
    }
}

// Function to print the grid
void printGrid(int grid[][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to update the grid
void updateGrid(int grid[][MAX_SIZE], int rows, int cols) {
    int neighbors = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int count = 0;
            int x = i - 1;
            int y = j - 1;
            while (x >= 0 && y >= 0 && x < rows && y < cols) {
                if (grid[x][y] == ALIVE) {
                    count++;
                }
                x--;
                y--;
            }
            x = i - 1;
            y = j + 1;
            while (x >= 0 && y < cols && x < rows && y < cols) {
                if (grid[x][y] == ALIVE) {
                    count++;
                }
                x--;
                y++;
            }
            x = i + 1;
            y = j - 1;
            while (x < rows && y >= 0 && x < rows && y < cols) {
                if (grid[x][y] == ALIVE) {
                    count++;
                }
                x++;
                y--;
            }
            x = i + 1;
            y = j + 1;
            while (x < rows && y < cols && x < rows && y < cols) {
                if (grid[x][y] == ALIVE) {
                    count++;
                }
                x++;
                y++;
            }
            if (grid[i][j] == ALIVE && count < 2 && count > 3) {
                neighbors = 0;
            } else if (grid[i][j] == DEAD && count == 3) {
                neighbors = 1;
            }
            grid[i][j] = neighbors;
        }
    }
}

// Function to get user input
int getInput() {
    printf("Enter the number of rows: ");
    int rows;
    scanf("%d", &rows);
    printf("Enter the number of columns: ");
    int cols;
    scanf("%d", &cols);
    return (rows * cols);
}

// Main function
int main() {
    int grid[MAX_SIZE][MAX_SIZE];
    initialize(grid, MAX_SIZE, MAX_SIZE);
    int input = getInput();
    printf("Initial grid:\n");
    printGrid(grid, MAX_SIZE, MAX_SIZE);
    for (int i = 0; i < input; i++) {
        printf("Enter the next state of the grid:\n");
        updateGrid(grid, MAX_SIZE, MAX_SIZE);
        printf("New grid:\n");
        printGrid(grid, MAX_SIZE, MAX_SIZE);
    }
    return 0;
}
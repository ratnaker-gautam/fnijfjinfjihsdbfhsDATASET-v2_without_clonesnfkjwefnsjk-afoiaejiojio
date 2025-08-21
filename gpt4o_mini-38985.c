//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4 // Grid size (4x4 means 16 cards)
#define MAX_ATTEMPTS 10

void initializeGrid(int grid[SIZE][SIZE]);
void shuffleGrid(int grid[SIZE][SIZE]);
void displayGrid(int grid[SIZE][SIZE], bool revealed[SIZE][SIZE]);
bool checkForMatch(int grid[SIZE][SIZE], int firstRow, int firstCol, int secondRow, int secondCol);
bool isGameWon(int attempts);
void promptUser(int *row, int *col);

int main() {
    int grid[SIZE][SIZE];
    bool revealed[SIZE][SIZE] = {false};
    int attempts = 0;
    int firstRow, firstCol, secondRow, secondCol;

    srand(time(0)); // Seed for random number generation
    initializeGrid(grid);
    shuffleGrid(grid);

    printf("Welcome to the Memory Game!\n");
    printf("You have %d attempts to find all the matching pairs.\n", MAX_ATTEMPTS);

    while (attempts < MAX_ATTEMPTS) {
        displayGrid(grid, revealed);

        printf("Select the first card (row and column): ");
        promptUser(&firstRow, &firstCol);
        if (revealed[firstRow][firstCol]) {
            printf("Card already revealed! Try again.\n");
            continue;
        }
        revealed[firstRow][firstCol] = true;
        displayGrid(grid, revealed);

        printf("Select the second card (row and column): ");
        promptUser(&secondRow, &secondCol);
        if (firstRow == secondRow && firstCol == secondCol) {
            printf("Cannot select the same card! Try again.\n");
            revealed[firstRow][firstCol] = false;
            continue;
        }
        revealed[secondRow][secondCol] = true;
        displayGrid(grid, revealed);

        attempts++;

        if (checkForMatch(grid, firstRow, firstCol, secondRow, secondCol)) {
            printf("Match found!\n");
            if (isGameWon(attempts)) {
                printf("Congratulations! You've found all pairs!\n");
                break;
            }
        } else {
            printf("No match. Try again.\n");
            revealed[firstRow][firstCol] = revealed[secondRow][secondCol] = false;
        }
    }

    if (attempts == MAX_ATTEMPTS) {
        printf("Game Over! You've used all your attempts.\n");
    }

    return 0;
}

void initializeGrid(int grid[SIZE][SIZE]) {
    int value = 1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = (i * SIZE + j) / 2 + 1; // Create pairs
        }
    }
}

void shuffleGrid(int grid[SIZE][SIZE]) {
    for (int i = SIZE * SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        // Swap the values
        int temp = grid[i / SIZE][i % SIZE];
        grid[i / SIZE][i % SIZE] = grid[j / SIZE][j % SIZE];
        grid[j / SIZE][j % SIZE] = temp;
    }
}

void displayGrid(int grid[SIZE][SIZE], bool revealed[SIZE][SIZE]) {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%2d ", grid[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

bool checkForMatch(int grid[SIZE][SIZE], int firstRow, int firstCol, int secondRow, int secondCol) {
    return grid[firstRow][firstCol] == grid[secondRow][secondCol];
}

bool isGameWon(int attempts) {
    return attempts == (SIZE * SIZE) / 2; // All pairs found
}

void promptUser(int *row, int *col) {
    scanf("%d %d", row, col);
    while (*row < 0 || *row >= SIZE || *col < 0 || *col >= SIZE) {
        printf("Invalid input. Please enter row and column between 0 and %d: ", SIZE - 1);
        scanf("%d %d", row, col);
    }
}
//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4 // Size of the grid
#define TOTAL_PAIRS (SIZE * SIZE / 2) // Total pairs in the grid
#define MAX_TRIES 20 // Maximum number of tries allowed

void initializeGrid(int grid[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    int numbers[TOTAL_PAIRS * 2];
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        numbers[i * 2] = i + 1; // Create pairs
        numbers[i * 2 + 1] = i + 1;
    }
    
    // Shuffle the numbers
    for (int i = TOTAL_PAIRS * 2 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
    
    // Fill the grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = numbers[i * SIZE + j];
            revealed[i][j] = 0; // Initially hide all cards
        }
    }
}

void printGrid(int grid[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("Memory Game Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("[%d] ", grid[i][j]);
            } else {
                printf("[*] ");
            }
        }
        printf("\n");
    }
}

int isGameWon(int revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (!revealed[i][j]) {
                return 0; // If there's still a card hidden, game is not won
            }
        }
    }
    return 1; // All cards revealed
}

int main() {
    srand(time(NULL));
    int grid[SIZE][SIZE];
    int revealed[SIZE][SIZE];

    initializeGrid(grid, revealed);

    printf("Welcome to the Memory Game!\n");
    printf("You have %d tries to match all pairs.\n", MAX_TRIES);

    int tries = 0;
    while (tries < MAX_TRIES) {
        printGrid(grid, revealed);
        int x1, y1, x2, y2;

        printf("Select first card (row column): ");
        scanf("%d %d", &x1, &y1);

        if (x1 < 0 || x1 >= SIZE || y1 < 0 || y1 >= SIZE || revealed[x1][y1]) {
            printf("Invalid selection, try again.\n");
            continue;
        }

        revealed[x1][y1] = 1; // Reveal first card
        printGrid(grid, revealed);
        
        printf("Select second card (row column): ");
        scanf("%d %d", &x2, &y2);

        if (x2 < 0 || x2 >= SIZE || y2 < 0 || y2 >= SIZE || revealed[x2][y2] || (x1 == x2 && y1 == y2)) {
            printf("Invalid selection, try again. Reverting first card.\n");
            revealed[x1][y1] = 0; // Hide first card again
            continue;
        }

        revealed[x2][y2] = 1; // Reveal second card
        printGrid(grid, revealed);

        // Check for a match
        if (grid[x1][y1] == grid[x2][y2]) {
            printf("It's a match!\n");
        } else {
            printf("Not a match. Try again.\n");
            revealed[x1][y1] = 0; // Hide first card again
            revealed[x2][y2] = 0; // Hide second card again
        }

        tries++;
        if (isGameWon(revealed)) {
            printf("Congratulations! You've matched all pairs!\n");
            break;
        }
    }

    if (tries == MAX_TRIES) {
        printf("Game over! You've used up all your tries.\n");
        printGrid(grid, revealed); // Show the final grid
    }

    return 0;
}
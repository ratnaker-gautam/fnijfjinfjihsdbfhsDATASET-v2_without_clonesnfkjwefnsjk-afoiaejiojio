//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_TREASURES 3
#define NUM_TRAPS 2

char grid[GRID_SIZE][GRID_SIZE];
int playerScore[2] = {0, 0};

void initializeGrid() {
    // Fill the grid with empty spaces
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    // Place treasures
    for (int i = 0; i < NUM_TREASURES; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (grid[x][y] == '.') {
            grid[x][y] = 'T'; // T for Treasure
        } else {
            i--; // Retry if the cell is not empty
        }
    }

    // Place traps
    for (int i = 0; i < NUM_TRAPS; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (grid[x][y] == '.') {
            grid[x][y] = 'X'; // X for Trap
        } else {
            i--; // Retry if the cell is not empty
        }
    }
}

void printGrid() {
    printf("\nGrid Layout (T = Treasure, X = Trap):\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int playMove(int player) {
    int x, y;

    printf("Player %d, enter your move (row and column): ", player + 1);
    scanf("%d %d", &x, &y);

    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        printf("Invalid move. Try again.\n");
        return playMove(player); // Recursive call for a valid move
    }

    if (grid[x][y] == 'T') {
        printf("Congratulations Player %d! You found a treasure!\n", player + 1);
        playerScore[player] += 10; // Gain points for finding treasure
        grid[x][y] = '.'; // Remove treasure from the grid
        return 1; // Move was successful
    } else if (grid[x][y] == 'X') {
        printf("Oh no! Player %d hit a trap!\n", player + 1);
        playerScore[player] -= 5; // Lose points for hitting a trap
        grid[x][y] = '.'; // Remove trap from the grid
        return 1; // Move was successful
    } else {
        printf("No treasure or trap at this location.\n");
        return 0; // No treasure or trap found, repeat move
    }
}

void displayScores() {
    printf("\nCurrent Scores:\n");
    for (int i = 0; i < 2; i++) {
        printf("Player %d: %d points\n", i + 1, playerScore[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    printf("Welcome to the Treasure Hunt Game!\n");
    printf("Each player will take turns to find treasures and avoid traps.\n");
    
    initializeGrid();
    printGrid();

    int gameActive = 1;
    int currentPlayer = 0;

    while (gameActive) {
        if (playMove(currentPlayer)) {
            displayScores();
            currentPlayer = (currentPlayer + 1) % 2; // Switch player turns
        }
        
        // Check game end condition (optional)
        int treasuresLeft = 0;
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j] == 'T') {
                    treasuresLeft++;
                }
            }
        }
        if (treasuresLeft == 0) {
            printf("All treasures found! Game over.\n");
            gameActive = 0;
        }
    }

    printf("Final Scores:\n");
    displayScores();
    return 0;
}
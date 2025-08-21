//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_TREASURES 3
#define NUM_TRAPS 3

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]);
void placeTreasures(char grid[GRID_SIZE][GRID_SIZE]);
void placeTraps(char grid[GRID_SIZE][GRID_SIZE]);
void displayGrid(char grid[GRID_SIZE][GRID_SIZE]);
int makeMove(char grid[GRID_SIZE][GRID_SIZE], int row, int col);
int isGameOver(int treasuresFound, int trapsTriggered);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    int treasuresFound = 0;
    int trapsTriggered = 0;
    int row, col;
    char choice;

    initializeGrid(grid);
    placeTreasures(grid);
    placeTraps(grid);

    printf("Welcome to the Treasure Hunt Game!\n");
    printf("Find all treasures while avoiding traps.\n");

    while (1) {
        displayGrid(grid);
        printf("Enter your move (row and column) separated by space (0-4): ");
        scanf("%d %d", &row, &col);

        if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        int result = makeMove(grid, row, col);
        if (result == 1) {
            treasuresFound++;
            printf("Congratulations! You found a treasure! Total treasures found: %d\n", treasuresFound);
        } else if (result == -1) {
            trapsTriggered++;
            printf("Oh no! You hit a trap! Total traps triggered: %d\n", trapsTriggered);
        }

        if (isGameOver(treasuresFound, trapsTriggered)) {
            break;
        }
    }

    printf("Game Over! Total treasures found: %d, Total traps triggered: %d\n", treasuresFound, trapsTriggered);
    return 0;
}

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void placeTreasures(char grid[GRID_SIZE][GRID_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_TREASURES; i++) {
        int row, col;
        do {
            row = rand() % GRID_SIZE;
            col = rand() % GRID_SIZE;
        } while (grid[row][col] != '.');
        grid[row][col] = 'T'; // T for Treasure
    }
}

void placeTraps(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < NUM_TRAPS; i++) {
        int row, col;
        do {
            row = rand() % GRID_SIZE;
            col = rand() % GRID_SIZE;
        } while (grid[row][col] != '.');
        grid[row][col] = 'X'; // X for Trap
    }
}

void displayGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("Current Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int makeMove(char grid[GRID_SIZE][GRID_SIZE], int row, int col) {
    if (grid[row][col] == 'T') {
        grid[row][col] = '*'; // Mark as found treasure
        return 1; // Treasure found
    } else if (grid[row][col] == 'X') {
        grid[row][col] = '!'; // Mark as hit trap
        return -1; // Trap triggered
    } else {
        printf("Nothing special here.\n");
        return 0; // Nothing
    }
}

int isGameOver(int treasuresFound, int trapsTriggered) {
    if (treasuresFound == NUM_TREASURES) {
        printf("You've found all the treasures! You win!\n");
        return 1; 
    }
    if (trapsTriggered >= 3) {
        printf("You've triggered too many traps! Game over!\n");
        return 1; 
    }
    return 0; // Game continues
}
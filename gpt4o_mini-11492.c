//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h> // for sleep

#define GRID_SIZE 5
#define NUM_TREASURES 3
#define NUM_TRAPS 2

// Function prototypes
void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], int treasures[NUM_TREASURES][2], int traps[NUM_TRAPS][2]);
void printGrid(char grid[GRID_SIZE][GRID_SIZE]);
int movePlayer(char grid[GRID_SIZE][GRID_SIZE], int playerPos[2], char direction);
int checkForTreasure(char grid[GRID_SIZE][GRID_SIZE], int playerPos[2]);
int checkForTrap(char grid[GRID_SIZE][GRID_SIZE], int playerPos[2]);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    int treasures[NUM_TREASURES][2];
    int traps[NUM_TRAPS][2];
    int playerPos[2] = {0, 0};      // Starting position of the player (top-left corner)
    char choice;
    int score = 0;
    
    // Initialize random seed
    srand(time(NULL));

    // Initialize grid with treasures and traps
    initializeGrid(grid, treasures, traps);
    
    printf("Welcome to the Treasure Hunt Game!\n");
    printf("Your objective is to collect the treasures without falling into traps.\n");

    while (1) {
        printGrid(grid);
        printf("Score: %d\n", score);
        printf("Choose your move (W/A/S/D to move, Q to quit): ");
        scanf(" %c", &choice);

        if (choice == 'Q' || choice == 'q') {
            printf("Thanks for playing! Your final score is: %d\n", score);
            break;
        }

        // Attempt to move player
        if (movePlayer(grid, playerPos, choice)) {
            // Check for treasure and trap
            if (checkForTreasure(grid, playerPos)) {
                score += 10;
                printf("You found a treasure! Score: %d\n", score);
            } else if (checkForTrap(grid, playerPos)) {
                score -= 5;
                printf("You fell into a trap! Score: %d\n", score);
            }
        } else {
            printf("Invalid move! Please stay within the grid.\n");
        }
        usleep(100000); // Sleep for 0.1 seconds for better performance on terminal
    }
    
    return 0;
}

// Function to initialize grid with treasures and traps
void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], int treasures[NUM_TREASURES][2], int traps[NUM_TRAPS][2]) {
    // Fill the grid with empty spaces
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    // Place treasures randomly
    for (int i = 0; i < NUM_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != '.');
        grid[x][y] = 'T';  // T for treasure
        treasures[i][0] = x;
        treasures[i][1] = y;
    }

    // Place traps randomly
    for (int i = 0; i < NUM_TRAPS; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != '.');
        grid[x][y] = 'X';  // X for trap
        traps[i][0] = x;
        traps[i][1] = y;
    }

    // Place player
    grid[0][0] = 'P';  // P for player
}

// Function to print the current state of the grid
void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to move the player
int movePlayer(char grid[GRID_SIZE][GRID_SIZE], int playerPos[2], char direction) {
    int newX = playerPos[0];
    int newY = playerPos[1];

    switch (direction) {
        case 'W': case 'w': newX--; break; // Move Up
        case 'S': case 's': newX++; break; // Move Down
        case 'A': case 'a': newY--; break; // Move Left
        case 'D': case 'd': newY++; break; // Move Right
        default: return 0;
    }

    // Check for boundaries
    if (newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE) {
        // Update grid
        grid[playerPos[0]][playerPos[1]] = '.'; // Set old position to empty
        playerPos[0] = newX;
        playerPos[1] = newY;
        grid[newX][newY] = 'P'; // Set new position to player
        return 1;
    }

    return 0;  // Invalid move
}

// Function to check for treasures
int checkForTreasure(char grid[GRID_SIZE][GRID_SIZE], int playerPos[2]) {
    return grid[playerPos[0]][playerPos[1]] == 'T';
}

// Function to check for traps
int checkForTrap(char grid[GRID_SIZE][GRID_SIZE], int playerPos[2]) {
    return grid[playerPos[0]][playerPos[1]] == 'X';
}
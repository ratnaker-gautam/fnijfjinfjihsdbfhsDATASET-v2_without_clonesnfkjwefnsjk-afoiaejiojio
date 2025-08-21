//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 5
#define TREASURES 3
#define OBSTACLES 5

char grid[SIZE][SIZE];
int playerX, playerY, treasuresFound;

void initializeGrid() {
    // Fill the grid with empty spaces
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            grid[i][j] = '.';

    // Place treasures randomly
    for (int i = 0; i < TREASURES; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != '.');  // Ensure that we don't overwrite

        grid[x][y] = 'T';  // Place a treasure
    }

    // Place obstacles randomly
    for (int i = 0; i < OBSTACLES; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != '.');  // Ensure that we don't overwrite

        grid[x][y] = 'X';  // Place an obstacle
    }

    // Start position of the player
    playerX = 0;
    playerY = 0;
    grid[playerX][playerY] = 'P';  // P for Player
    treasuresFound = 0;
}

void displayGrid() {
    system("clear");  // Clear the console for Linux
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Treasures found: %d/%d\n", treasuresFound, TREASURES);
}

bool movePlayer(char direction) {
    int newX = playerX;
    int newY = playerY;

    switch (direction) {
        case 'w': newX--; break; // Up
        case 's': newX++; break; // Down
        case 'a': newY--; break; // Left
        case 'd': newY++; break; // Right
        default: return false;    // Invalid input
    }

    // Check boundaries
    if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
        printf("You can't move outside the grid!\n");
        return false;
    }

    // Check for obstacles
    if (grid[newX][newY] == 'X') {
        printf("You hit an obstacle!\n");
        return false;
    }

    // Move the player
    if (grid[newX][newY] == 'T') {
        treasuresFound++;
        printf("You found a treasure!\n");
    }

    // Update the grid
    grid[playerX][playerY] = '.';
    playerX = newX;
    playerY = newY;
    grid[playerX][playerY] = 'P';  // Update player position

    return true;
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    initializeGrid();
    char direction;

    while (treasuresFound < TREASURES) {
        displayGrid();
        printf("Move (w/a/s/d): ");
        scanf(" %c", &direction);  // Read user input

        if (!movePlayer(direction)) {
            printf("Invalid move! Try again.\n");
        }
    }

    displayGrid();
    printf("Congratulations! You found all the treasures!\n");

    return 0;
}
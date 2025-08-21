//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 10
#define TREASURES 5
#define TRAPS 5

char grid[SIZE][SIZE];
int playerX, playerY;
int treasuresFound = 0;
int trapsHit = 0;

void initializeGame() {
    // Initialize the grid with empty spaces
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            grid[i][j] = '.';

    // Place treasures
    for (int t = 0; t < TREASURES; t++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != '.');
        grid[x][y] = 'T'; // T represents Treasure
    }
    
    // Place traps
    for (int r = 0; r < TRAPS; r++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != '.');
        grid[x][y] = 'X'; // X represents Trap
    }

    // Initialize player position
    playerX = rand() % SIZE;
    playerY = rand() % SIZE;
    while (grid[playerX][playerY] != '.') {
        playerX = rand() % SIZE;
        playerY = rand() % SIZE;
    }
}

void displayGrid() {
    printf("\nGrid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == playerX && j == playerY) {
                printf("P "); // P represents Player
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("Treasures found: %d | Traps hit: %d\n", treasuresFound, trapsHit);
}

bool isGameOver() {
    return trapsHit >= 3;
}

void movePlayer(char direction) {
    int newX = playerX, newY = playerY;
    
    switch (direction) {
        case 'w': newX--; break; // Move up
        case 's': newX++; break; // Move down
        case 'a': newY--; break; // Move left
        case 'd': newY++; break; // Move right
        default:
            printf("Invalid move! Use w (up), s (down), a (left), d (right).\n");
            return;
    }
    
    if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
        printf("You hit the boundary! Choose a different direction!\n");
        return;
    }
    
    playerX = newX;
    playerY = newY;

    if (grid[playerX][playerY] == 'T') {
        treasuresFound++;
        grid[playerX][playerY] = '.'; // Collect treasure
        printf("Congratulations! You found a treasure!\n");
    } else if (grid[playerX][playerY] == 'X') {
        trapsHit++;
        grid[playerX][playerY] = '.'; // Remove trap after stepping on it
        printf("Ouch! You hit a trap!\n");
    }
}

int main() {
    srand(time(NULL));
    initializeGame();

    printf("Welcome to the Treasure Hunt Game!\n");
    printf("Explore the grid to find treasures while avoiding traps!\n");
    
    while (!isGameOver()) {
        displayGrid();
        
        char move;
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &move);
        
        movePlayer(move);
    }

    printf("Game Over! You hit too many traps!\n");
    printf("You found %d treasures!\n", treasuresFound);
    return 0;
}
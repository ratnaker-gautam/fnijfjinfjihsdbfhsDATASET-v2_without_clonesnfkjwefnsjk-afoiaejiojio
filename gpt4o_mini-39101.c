//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 5 // Grid size
#define T 10 // Total treasures
#define R 5 // Total traps
#define I 'I' // Initial position
#define TCH 'T' // Treasure character
#define TRP 'X' // Trap character
#define P '.'

char grid[G][G];
int posX = 0, posY = 0, treasures = 0;

void initialize() {
    for (int i = 0; i < G; i++)
        for (int j = 0; j < G; j++)
            grid[i][j] = P; // Set grid to default
    grid[posX][posY] = I; // Set initial character
}

void placeTreasures() {
    int count = 0;
    while (count < T) {
        int x = rand() % G;
        int y = rand() % G;
        if (grid[x][y] == P) {
            grid[x][y] = TCH;
            count++;
        }
    }
}

void placeTraps() {
    int count = 0;
    while (count < R) {
        int x = rand() % G;
        int y = rand() % G;
        if (grid[x][y] == P) {
            grid[x][y] = TRP;
            count++;
        }
    }
}

void displayGrid() {
    for (int i = 0; i < G; i++) {
        for (int j = 0; j < G; j++)
            printf("%c ", grid[i][j]);
        printf("\n");
    }
}

int move(char direction) {
    grid[posX][posY] = P; // Clear old position
    switch (direction) {
        case 'w': if (posX > 0) posX--; break;
        case 's': if (posX < G - 1) posX++; break;
        case 'a': if (posY > 0) posY--; break;
        case 'd': if (posY < G - 1) posY++; break;
        default: return 0; // Invalid move
    }
    
    // Check the new position
    if (grid[posX][posY] == TCH) {
        treasures++;
        printf("Found a treasure! Total Treasures: %d\n", treasures);
    } else if (grid[posX][posY] == TRP) {
        printf("Oh no! You hit a trap! Game Over!\n");
        return -1; // Game over
    }
    
    grid[posX][posY] = I; // Update new position
    return 1; // Successful move
}

int main() {
    srand(time(0));
    initialize();
    placeTreasures();
    placeTraps();

    char moveDir;
    while (1) {
        displayGrid();
        printf("Enter move (w/a/s/d): ");
        scanf(" %c", &moveDir);
        int status = move(moveDir);
        if (status == -1) break; // Exit on game over
    }
    
    printf("Game Over! You collected %d treasures.\n", treasures);
    return 0;
}
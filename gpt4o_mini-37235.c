//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_TREASURES 3
#define NUM_TRAPS 2

typedef struct {
    int x;
    int y;
} Position;

void initializeGame(char grid[GRID_SIZE][GRID_SIZE], Position treasures[NUM_TREASURES], Position traps[NUM_TRAPS]) {
    int i, j;
    int placedTreasures = 0, placedTraps = 0;
    
    // Initialize the grid with empty spaces
    for (i = 0; i < GRID_SIZE; i++)
        for (j = 0; j < GRID_SIZE; j++)
            grid[i][j] = '.';

    // Place treasures
    while (placedTreasures < NUM_TREASURES) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (grid[x][y] == '.') {
            grid[x][y] = 'T'; // Mark treasure
            treasures[placedTreasures++] = (Position){x, y};
        }
    }

    // Place traps
    while (placedTraps < NUM_TRAPS) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (grid[x][y] == '.') {
            grid[x][y] = 'X'; // Mark trap
            traps[placedTraps++] = (Position){x, y};
        }
    }
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE], Position player) {
    system("clear"); // Clear the terminal (works on Linux)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf("P "); // Player position
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char grid[GRID_SIZE][GRID_SIZE];
    Position treasures[NUM_TREASURES];
    Position traps[NUM_TRAPS];
    Position player = {0, 0}; // Starting position
    int treasuresFound = 0;
    char move;

    initializeGame(grid, treasures, traps);

    while (1) {
        printGrid(grid, player);
        printf("Use WASD to move (W=up, A=left, S=down, D=right) or Q to quit: ");
        move = getchar();
        getchar(); // To consume the newline character
        
        int newX = player.x;
        int newY = player.y;

        // Determine new position
        switch (move) {
            case 'W': case 'w':
                newX = (player.x - 1 >= 0) ? player.x - 1 : 0; break;
            case 'S': case 's':
                newX = (player.x + 1 < GRID_SIZE) ? player.x + 1 : GRID_SIZE - 1; break;
            case 'A': case 'a':
                newY = (player.y - 1 >= 0) ? player.y - 1 : 0; break;
            case 'D': case 'd':
                newY = (player.y + 1 < GRID_SIZE) ? player.y + 1 : GRID_SIZE - 1; break;
            case 'Q': case 'q':
                printf("Thanks for playing!\n");
                return 0;
        }

        // Check the new position
        player.x = newX;
        player.y = newY;

        if (grid[player.x][player.y] == 'T') {
            treasuresFound++;
            printf("You found a treasure! Total treasures found: %d\n", treasuresFound);
            grid[player.x][player.y] = '.'; // Remove the treasure from the grid
        } else if (grid[player.x][player.y] == 'X') {
            printf("Oh no! You fell into a trap. Game over!\n");
            break;
        }

        // Check if all treasures are found
        if (treasuresFound == NUM_TREASURES) {
            printf("Congratulations! You found all the treasures!\n");
            break;
        }
    }
    
    return 0;
}
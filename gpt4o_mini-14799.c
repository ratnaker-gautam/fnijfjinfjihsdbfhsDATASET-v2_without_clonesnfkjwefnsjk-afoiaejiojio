//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURE 'T'
#define TRAP 'X'
#define EMPTY ' '
#define PLAYER 'P'

void initializeGrid(char grid[SIZE][SIZE], int *treasureCount, int *trapCount) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    
    // Place treasures
    *treasureCount = rand() % 6 + 1; // 1 to 6 treasures
    for (int t = 0; t < *treasureCount; t++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TREASURE;
    }

    // Place traps
    *trapCount = rand() % 6 + 1; // 1 to 6 traps
    for (int t = 0; t < *trapCount; t++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TRAP;
    }
}

void printGrid(char grid[SIZE][SIZE], int playerX, int playerY) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == playerX && j == playerY) {
                printf("%c ", PLAYER);
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    char grid[SIZE][SIZE];
    int playerX = 0, playerY = 0; // Player starting position
    int treasureCount, trapCount;
    int treasuresCollected = 0;

    srand(time(NULL));
    initializeGrid(grid, &treasureCount, &trapCount);

    printf("Welcome to the Treasure Hunt Game!\n");
    printf("You are represented by 'P'. Find treasures 'T' and avoid traps 'X'.\n");
    printf("Collect all treasures to win!\n");

    while (treasuresCollected < treasureCount) {
        printGrid(grid, playerX, playerY);
        printf("Treasures collected: %d\n", treasuresCollected);
        printf("Enter your move (WASD): ");
        
        char move;
        scanf(" %c", &move);
        
        int newX = playerX, newY = playerY;

        switch (move) {
            case 'W':
            case 'w':
                newX--;
                break;
            case 'A':
            case 'a':
                newY--;
                break;
            case 'S':
            case 's':
                newX++;
                break;
            case 'D':
            case 'd':
                newY++;
                break;
            default:
                printf("Invalid move! Use WASD keys to move.\n");
                continue;
        }

        // Check boundaries
        if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
            printf("You hit the edge of the grid! Try again.\n");
            continue;
        }

        // Update player position
        playerX = newX;
        playerY = newY;

        // Check for treasures or traps
        if (grid[playerX][playerY] == TREASURE) {
            treasuresCollected++;
            printf("You found a treasure! Total treasures collected: %d\n", treasuresCollected);
        } else if (grid[playerX][playerY] == TRAP) {
            printf("Oh no! You hit a trap. Game over.\n");
            break;
        }
    }

    if (treasuresCollected == treasureCount) {
        printf("Congratulations! You collected all the treasures!\n");
    }

    return 0;
}
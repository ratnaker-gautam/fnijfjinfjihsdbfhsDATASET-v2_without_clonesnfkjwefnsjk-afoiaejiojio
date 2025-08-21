//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURE 'T'
#define TRAP 'X'
#define EMPTY '.'
#define PLAYER 'P'

void initializeGame(char grid[SIZE][SIZE]);
void printGrid(char grid[SIZE][SIZE]);
void movePlayer(char grid[SIZE][SIZE], int *playerX, int *playerY, char direction);
int isValidMove(int x, int y);
void checkGameStatus(char grid[SIZE][SIZE], int playerX, int playerY, int *treasuresFound);

int main() {
    char grid[SIZE][SIZE];
    int playerX = 0, playerY = 0, treasuresFound = 0, moves = 10;

    srand(time(NULL));
    initializeGame(grid);
    
    while (moves > 0 && treasuresFound < 3) {
        printGrid(grid);
        printf("Moves left: %d\nTreasures found: %d\n", moves, treasuresFound);
        printf("Enter your move (W/A/S/D): ");
        
        char move;
        scanf(" %c", &move);
        
        movePlayer(grid, &playerX, &playerY, move);
        checkGameStatus(grid, playerX, playerY, &treasuresFound);
        
        moves--;
    }

    if (treasuresFound >= 3) {
        printf("Congratulations! You found all the treasures!\n");
    } else {
        printf("Game over! You ran out of moves.\n");
    }

    return 0;
}

void initializeGame(char grid[SIZE][SIZE]) {
    int i, j;

    // Fill the grid with empty spaces
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }

    // Randomly place treasures
    for (i = 0; i < 3; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TREASURE;
    }

    // Randomly place traps
    for (i = 0; i < 3; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TRAP;
    }

    // Place the player at the starting position
    grid[0][0] = PLAYER;
}

void printGrid(char grid[SIZE][SIZE]) {
    int i, j;
    printf("\nGrid:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(char grid[SIZE][SIZE], int *playerX, int *playerY, char direction) {
    int newX = *playerX;
    int newY = *playerY;

    switch(direction) {
        case 'W':
        case 'w':
            newX--; // Move Up
            break;
        case 'S':
        case 's':
            newX++; // Move Down
            break;
        case 'A':
        case 'a':
            newY--; // Move Left
            break;
        case 'D':
        case 'd':
            newY++; // Move Right
            break;
        default:
            printf("Invalid move! Use W/A/S/D.\n");
            return;
    }

    if (isValidMove(newX, newY)) {
        grid[*playerX][*playerY] = EMPTY; // Leave the previous position
        *playerX = newX;
        *playerY = newY;
        grid[*playerX][*playerY] = PLAYER; // Move to the new position
    } else {
        printf("Invalid move! You hit the edge of the grid.\n");
    }
}

int isValidMove(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

void checkGameStatus(char grid[SIZE][SIZE], int playerX, int playerY, int *treasuresFound) {
    if (grid[playerX][playerY] == TREASURE) {
        printf("You found a treasure!\n");
        (*treasuresFound)++;
        grid[playerX][playerY] = EMPTY; // Remove the treasure from the grid
    } else if (grid[playerX][playerY] == TRAP) {
        printf("You hit a trap! Game over!\n");
        exit(0); // End the game immediately if hit a trap
    }
}
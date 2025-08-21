//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 20
#define MAX_PLAYERS 4
#define SHAPE_COUNT 3

typedef struct {
    int id;
    char name[30];
    char shape;
} Player;

char grid[GRID_SIZE][GRID_SIZE];
Player players[MAX_PLAYERS];
int playerCount = 0;

// Function to initialize the grid
void initGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

// Function to display the grid
void displayGrid() {
    printf("\nGrid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to add a player
void addPlayer(char *name, char shape) {
    if (playerCount < MAX_PLAYERS) {
        players[playerCount].id = playerCount + 1;
        strcpy(players[playerCount].name, name);
        players[playerCount].shape = shape;
        playerCount++;
        printf("Player %s added with shape %c\n", name, shape);
    } else {
        printf("Maximum player limit reached!\n");
    }
}

// Function to draw shapes on the grid
void drawShape(int playerIndex, int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        printf("Invalid position to draw shape!\n");
        return;
    }
    char shapeChar = players[playerIndex].shape;

    // Simple case handling for different shapes
    if (shapeChar == 'C') { // Circle
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if ((i * i + j * j) <= 1) {
                    if (x + i >= 0 && x + i < GRID_SIZE && y + j >= 0 && y + j < GRID_SIZE)
                        grid[x + i][y + j] = shapeChar;
                }
            }
        }
    } else if (shapeChar == 'S') { // Square
        if (x < GRID_SIZE - 1 && y < GRID_SIZE - 1) {
            grid[x][y] = shapeChar;
            grid[x + 1][y] = shapeChar;
            grid[x][y + 1] = shapeChar;
            grid[x + 1][y + 1] = shapeChar;
        }
    } else if (shapeChar == 'T') { // Triangle
        if (y < GRID_SIZE - 1) {
            grid[x][y] = shapeChar;
            if (x + 1 < GRID_SIZE) {
                grid[x + 1][y] = shapeChar;
                grid[x + 1][y + 1] = shapeChar;
            }
            if (x + 1 < GRID_SIZE && y - 1 >= 0) {
                grid[x + 1][y - 1] = shapeChar;
            }
        }
    }
    printf("%s drew a %c at (%d, %d)\n", players[playerIndex].name, shapeChar, x, y);
}

// Main game loop
int main() {
    initGrid();
    char playerName[30];
    char shape;

    // Create players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        scanf("%s", playerName);
        printf("Choose shape for Player %d (C: Circle, S: Square, T: Triangle): ", i + 1);
        scanf(" %c", &shape);
        addPlayer(playerName, shape);
    }

    // Game turns
    for (int turn = 0; turn < 5; turn++) { // Each player will have a turn 5 times
        for (int i = 0; i < playerCount; i++) {
            int x, y;
            displayGrid();
            printf("%s's turn. Enter coordinates to draw (x y): ", players[i].name);
            scanf("%d %d", &x, &y);
            drawShape(i, x, y);
        }
    }

    displayGrid(); // final display
    printf("Game Over! Thank you for playing!\n");
    return 0;
}
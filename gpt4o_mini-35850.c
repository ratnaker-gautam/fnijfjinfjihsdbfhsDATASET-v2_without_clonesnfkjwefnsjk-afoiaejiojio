//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10
#define EMPTY '.'
#define PLAYER1 'O'
#define PLAYER2 'X'

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]);
void printGrid(char grid[GRID_SIZE][GRID_SIZE]);
int placeShape(char grid[GRID_SIZE][GRID_SIZE], int player, int x, int y, char shape);
int checkWin(char grid[GRID_SIZE][GRID_SIZE], char shape);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    int currentPlayer = 1;
    int x, y;
    char shape;

    initializeGrid(grid);

    while (1) {
        printGrid(grid);
        printf("Player %d's turn! Choose your shape (O for Circle, X for Square): ", currentPlayer);
        scanf(" %c", &shape);
        if (shape != PLAYER1 && shape != PLAYER2) {
            printf("Invalid shape! Choose 'O' or 'X' only.\n");
            continue;
        }

        printf("Enter the x and y coordinates to place your shape (0-%d): ", GRID_SIZE - 1);
        scanf("%d %d", &x, &y);

        if (placeShape(grid, currentPlayer, x, y, shape) == 0) {
            printf("Placed at (%d, %d)\n", x, y);
            if (checkWin(grid, shape)) {
                printGrid(grid);
                printf("Player %d wins!\n", currentPlayer);
                break;
            }
            currentPlayer = (currentPlayer == 1) ? 2 : 1;  // Switch player
        } else {
            printf("Cell already taken or out of bounds! Try again.\n");
        }
    }

    return 0;
}

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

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

int placeShape(char grid[GRID_SIZE][GRID_SIZE], int player, int x, int y, char shape) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return -1; // Out of bounds
    }
    if (grid[x][y] != EMPTY) {
        return -1; // Cell already taken
    }
    grid[x][y] = shape;
    return 0; // Successfully placed
}

int checkWin(char grid[GRID_SIZE][GRID_SIZE], char shape) {
    // Check rows and columns for a win
    for (int i = 0; i < GRID_SIZE; i++) {
        if ((grid[i][0] == shape && grid[i][1] == shape && grid[i][2] == shape) || 
            (grid[0][i] == shape && grid[1][i] == shape && grid[2][i] == shape)) {
            return 1; // win found
        }
    }

    // Check diagonals for a win
    if ((grid[0][0] == shape && grid[1][1] == shape && grid[2][2] == shape) || 
        (grid[0][2] == shape && grid[1][1] == shape && grid[2][0] == shape)) {
        return 1; // win found
    }

    return 0; // no win
}
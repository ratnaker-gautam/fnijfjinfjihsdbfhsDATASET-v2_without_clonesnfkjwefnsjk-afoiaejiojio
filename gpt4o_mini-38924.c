//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURE 'T'
#define TRAP 'X'
#define EMPTY '.'
#define PLAYER1 '1'
#define PLAYER2 '2'

void initializeGrid(char grid[SIZE][SIZE]) {
    // Fill the grid with EMPTY spaces
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }

    // Place random treasures
    for (int t = 0; t < 3; t++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        while (grid[x][y] != EMPTY) {
            x = rand() % SIZE;
            y = rand() % SIZE;
        }
        grid[x][y] = TREASURE;
    }

    // Place random traps
    for (int t = 0; t < 3; t++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        while (grid[x][y] != EMPTY) {
            x = rand() % SIZE;
            y = rand() % SIZE;
        }
        grid[x][y] = TRAP;
    }
}

void printGrid(char grid[SIZE][SIZE]) {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int movePlayer(char grid[SIZE][SIZE], int *x, int *y, char player) {
    int newX, newY;
    printf("Player %c, enter your move (row and column): ", player);
    scanf("%d %d", &newX, &newY);

    // Check bounds
    if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
        printf("Invalid move! Out of bounds.\n");
        return 0;
    }

    // Check if the cell is already occupied
    if (grid[newX][newY] == PLAYER1 || grid[newX][newY] == PLAYER2) {
        printf("Invalid move! Cell already occupied.\n");
        return 0;
    }

    // Update the player's position
    if (grid[newX][newY] == TREASURE) {
        printf("Congratulations Player %c! You found a treasure!\n", player);
        grid[newX][newY] = player;
        return 1; // Found treasure
    } 
    else if (grid[newX][newY] == TRAP) {
        printf("Oh no! Player %c fell into a trap!\n", player);
        grid[newX][newY] = player;
        return -1; // Fell into trap
    } 
    else {
        grid[newX][newY] = player;
        return 0; // Just a move
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    char grid[SIZE][SIZE];
    int p1_x = 0, p1_y = 0;
    int p2_x = 0, p2_y = 1;
    int p1_points = 0, p2_points = 0;
    int turn = 0; // Turn indicator (0 for player 1, 1 for player 2)

    initializeGrid(grid);
    while (1) {
        printGrid(grid);
        if (turn == 0) {
            int result = movePlayer(grid, &p1_x, &p1_y, PLAYER1);
            if (result == 1) {
                p1_points++;
            } else if (result == -1) {
                break; // Player 1 loses
            }
            turn = 1; // Switch to player 2
        } else {
            int result = movePlayer(grid, &p2_x, &p2_y, PLAYER2);
            if (result == 1) {
                p2_points++;
            } else if (result == -1) {
                break; // Player 2 loses
            }
            turn = 0; // Switch to player 1
        }
    }

    printf("Game Over! Final Scores:\n");
    printf("Player 1 points: %d\n", p1_points);
    printf("Player 2 points: %d\n", p2_points);
    return 0;
}
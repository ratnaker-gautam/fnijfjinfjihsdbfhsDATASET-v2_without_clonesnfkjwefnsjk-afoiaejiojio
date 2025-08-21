//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10
#define EMPTY ' '
#define OBSTACLE '#'
#define ANT 'A'
#define TARGET 'X'

// Directions for movement (up, down, left, right)
int directions[4][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };

// Function prototype
void printGrid(char grid[MAX][MAX]);
bool isValidMove(char grid[MAX][MAX], int x, int y);
bool findPath(char grid[MAX][MAX], int x, int y);

int main() {
    char grid[MAX][MAX] = {
        { EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, TARGET, EMPTY },
        { EMPTY, OBSTACLE, EMPTY, OBSTACLE, EMPTY, OBSTACLE, EMPTY, OBSTACLE, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, EMPTY, OBSTACLE, OBSTACLE, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, EMPTY },
        { EMPTY, OBSTACLE, EMPTY, OBSTACLE, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, OBSTACLE, OBSTACLE, EMPTY },
        { EMPTY, OBSTACLE, OBSTACLE, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, EMPTY, OBSTACLE, EMPTY, EMPTY },
        { EMPTY, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, EMPTY }
    };

    printf("Welcome to the Ant Squad's Pathfinding Adventure!\n\n");
    printGrid(grid);
    
    // Position the ant on the starting point (0,0) and target on (0,8)
    int startX = 0, startY = 0;
    printf("Ant is currently at (%d, %d). Let the adventure begin!\n", startX, startY);

    // Start the quest for food (a.k.a. TARGET!)
    if (findPath(grid, startX, startY)) {
        printf("\nHurray! The ant found the target!\n");
    } else {
        printf("\nOh no! The ant got lost and ended up back at the ant hill!\n");
    }

    printf("Final position of the ant:\n");
    printGrid(grid);
    
    return 0;
}

void printGrid(char grid[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

bool isValidMove(char grid[MAX][MAX], int x, int y) {
    // Check if the move is within bounds and not an obstacle
    if (x < 0 || x >= MAX || y < 0 || y >= MAX || grid[x][y] == OBSTACLE) {
        return false;
    }
    return true;
}

bool findPath(char grid[MAX][MAX], int x, int y) {
    // Base cases
    if (grid[x][y] == TARGET) {
        printf("The ant reached the target at (%d, %d) and is now a hero of the colony!\n", x, y);
        return true;
    }
    if (!isValidMove(grid, x, y) || grid[x][y] == ANT) {
        return false; // If it's not valid or already visited
    }

    // Mark the current position as visited
    grid[x][y] = ANT;
    printf("Ant is now at (%d, %d). Searching for snacks...\n", x, y);

    // Explore all possible directions
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (findPath(grid, newX, newY)) {
            return true; // If the target is found in any direction
        }
    }

    // Unmark the current position (backtrack)
    grid[x][y] = EMPTY;
    printf("The ant left (%d, %d). Time to explore other directions...\n", x, y);
    return false;
}
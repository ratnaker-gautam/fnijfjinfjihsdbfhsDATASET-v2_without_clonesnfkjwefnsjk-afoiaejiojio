//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10
#define SPACE ' '
#define WALL '#'
#define PATH '.'
#define VISITED 'V'

typedef struct {
    int x;
    int y;
} Position;

char maze[MAZE_SIZE][MAZE_SIZE] = {
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL},
    {WALL, SPACE, SPACE, WALL, SPACE, SPACE, SPACE, WALL, SPACE, WALL},
    {WALL, SPACE, WALL, WALL, WALL, SPACE, WALL, WALL, SPACE, WALL},
    {WALL, SPACE, SPACE, SPACE, WALL, SPACE, SPACE, SPACE, SPACE, WALL},
    {WALL, WALL, WALL, SPACE, WALL, WALL, WALL, WALL, SPACE, WALL},
    {WALL, SPACE, SPACE, SPACE, SPACE, SPACE, WALL, SPACE, SPACE, WALL},
    {WALL, WALL, WALL, WALL, WALL, SPACE, WALL, WALL, WALL, WALL},
    {WALL, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, WALL},
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL},
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL}
};

void displayMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(Position pos) {
    return (pos.x >= 0 && pos.x < MAZE_SIZE && pos.y >= 0 && pos.y < MAZE_SIZE && (maze[pos.x][pos.y] == SPACE || maze[pos.x][pos.y] == PATH));
}

bool solveMaze(Position pos) {
    if (pos.x == MAZE_SIZE - 1 && pos.y == MAZE_SIZE - 2) { // Reached the end
        maze[pos.x][pos.y] = PATH; // Mark the path
        return true;
    }

    if (isSafe(pos)) {
        maze[pos.x][pos.y] = PATH; // Mark the position as part of the path

        // Move in different directions
        Position moves[] = {{pos.x + 1, pos.y}, {pos.x, pos.y + 1}, {pos.x - 1, pos.y}, {pos.x, pos.y - 1}};
        
        for (int i = 0; i < 4; i++) {
            if (solveMaze(moves[i])) {
                return true;
            }
        }

        // If none of the moves worked out, backtrack
        maze[pos.x][pos.y] = VISITED; // Mark already visited
    }
    return false;
}

void resetMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == VISITED) {
                maze[i][j] = SPACE; // Reset to empty space
            }
        }
    }
}

int main() {
    Position start = {1, 1}; // Starting position
    displayMaze();
    
    printf("\nStarting Maze Solver...\n");

    if (solveMaze(start)) {
        printf("\nMaze solved! The path is marked as '.' (dots):\n");
        displayMaze();
    } else {
        printf("\nNo path found in the maze.\n");
    }

    resetMaze(); // Reset for potential reruns
    return 0;
}
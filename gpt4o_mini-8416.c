//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 7
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'
#define VISITED 'o'

typedef struct {
    int x;
    int y;
} Position;

char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#'},
    {'#', 'S', ' ', '#', ' ', 'E', '#'},
    {'#', ' ', ' ', '#', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', '#', '#', ' ', '#', '#', '#'},
    {'#', '#', '#', '#', '#', '#', '#'}
};

void printMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int findPath(Position pos) {
    if (pos.x < 0 || pos.x >= MAZE_SIZE || pos.y < 0 || pos.y >= MAZE_SIZE) return 0;
    if (maze[pos.x][pos.y] == WALL || maze[pos.x][pos.y] == VISITED) return 0; 

    if (maze[pos.x][pos.y] == END) {
        return 1; // Reached the end
    }

    maze[pos.x][pos.y] = VISITED; // Mark as visited

    // Check all directions: down, up, right, left
    Position directions[4] = { {pos.x + 1, pos.y}, {pos.x - 1, pos.y}, {pos.x, pos.y + 1}, {pos.x, pos.y - 1} };

    for (int i = 0; i < 4; i++) {
        if (findPath(directions[i])) {
            return 1; // Path found
        }
    }

    // Backtrack
    maze[pos.x][pos.y] = PATH; 
    return 0; 
}

int main() {
    printf("Original Maze:\n");
    printMaze();

    Position start;
    start.x = 1; // Starting row
    start.y = 1; // Starting column

    if (findPath(start)) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    printf("Maze after pathfinding:\n");
    printMaze();

    return 0;
}
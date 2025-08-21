//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10
#define EMPTY_CELL ' '
#define WALL_CELL '#'
#define PATH_CELL '.'
#define START_CELL 'S'
#define END_CELL 'E'

char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', 'S', ' ', '#', ' ', ' ', ' ', '#', 'E', '#'},
    {'#', ' ', '#', '#', ' ', '#', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

typedef struct {
    int x;
    int y;
} Position;

Position direction[4] = {
    {0, 1},   // right
    {1, 0},   // down
    {0, -1},  // left
    {-1, 0},  // up
};

void printMaze() {
    printf("\n");
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && (maze[x][y] == EMPTY_CELL || maze[x][y] == END_CELL));
}

bool traverseMaze(Position pos) {
    if (maze[pos.x][pos.y] == END_CELL) {
        return true; // The end has been reached.
    }

    // Mark the cell as part of the path.
    maze[pos.x][pos.y] = PATH_CELL;

    for (int i = 0; i < 4; i++) {
        int newX = pos.x + direction[i].x;
        int newY = pos.y + direction[i].y;

        if (isValidMove(newX, newY)) {
            Position next = {newX, newY};

            if (traverseMaze(next)) {
                return true; // Success, return up the recursion.
            }
        }
    }

    // Unmark and backtrack as we are in a dead end.
    maze[pos.x][pos.y] = EMPTY_CELL;
    return false; // No solution found from this position.
}

int main() {
    printf("~~~ A Journey Through the Surreal Maze ~~~\n\n");
    printMaze();

    // Find the starting position
    Position start;

    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == START_CELL) {
                start.x = i;
                start.y = j;
                break;
            }
        }
    }

    // Begin the labyrinth dance
    printf("\nDancing through the maze...\n");
    if (traverseMaze(start)) {
        printf("\n🎉 A path has been found through the labyrinth of surrealism! 🎉\n");
    } else {
        printf("\n⛔ Alas, no path exists through this dreamscape! ⛔\n");
    }

    printMaze();
    return 0;
}
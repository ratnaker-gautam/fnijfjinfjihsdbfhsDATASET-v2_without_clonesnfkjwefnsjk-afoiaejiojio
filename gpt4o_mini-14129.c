//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10

// Function prototypes
void printMaze(char maze[N][N]);
bool isSafe(int x, int y, char maze[N][N]);
bool findPath(char maze[N][N], int x, int y, int destX, int destY);
void humorousIntro();

int main() {
    humorousIntro();

    char maze[N][N] = {
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', ' ', '#', '#', '#', '#', ' ', '#'},
        {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
        {'#', ' ', '#', '#', '#', '#', ' ', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', ' ', '#', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    };

    printf("Here is the maze:\n");
    printMaze(maze);

    int startX = 1, startY = 1;
    int destX = 8, destY = 8;

    if (findPath(maze, startX, startY, destX, destY)) {
        printf("Hooray! The path to the treasure has been found!\n");
    } else {
        printf("Alas! No treasure today... But there are more mazes to conquer!\n");
    }

    return 0;
}

void humorousIntro() {
    printf("Welcome to the Maze of Madness!\n");
    printf("There are rumors of treasure hidden somewhere inside...\n");
    printf("But beware! This maze might just lead you to the land of lost socks!\n");
    printf("Get ready to rumble, as we embark on a pathfinding adventure!\n\n");
}

void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int x, int y, char maze[N][N]) {
    // Check if the move is valid
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == ' ');
}

bool findPath(char maze[N][N], int x, int y, int destX, int destY) {
    // Check if we've reached the destination
    if (x == destX && y == destY) {
        printf("Found the treasure! 🎉\n");
        return true;
    }

    // Check if the current position is safe to proceed
    if (isSafe(x, y, maze)) {
        // Mark this cell as part of the path
        maze[x][y] = '.';

        // Move forward in the direction of the treasure, one step at a time!
        if (findPath(maze, x + 1, y, destX, destY)) return true; // Move Down
        if (findPath(maze, x, y + 1, destX, destY)) return true; // Move Right
        if (findPath(maze, x - 1, y, destX, destY)) return true; // Move Up
        if (findPath(maze, x, y - 1, destX, destY)) return true; // Move Left

        // If none of the paths worked out, backtrack...
        maze[x][y] = ' '; // Mark as unvisited
    }
    return false; // No path was found that leads to the treasure
}